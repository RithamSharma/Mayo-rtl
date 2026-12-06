// Row-streaming matrix datapath. Implements B=P1*O+P2 and C=O^T*B.
// The same vector MAC hardware is reused in MM1 and MM2, avoiding a second
// large arithmetic array. Default 64 lanes x 8 columns = 512 GF products.
// Input coefficient format is the official 256-bit bitsliced AES word.
// Output is a 256-bit bitsliced word from Upper(C), requested synchronously.
module mayo_matrix_engine #(
    parameter integer LANES=64,COLS=8,TRIANGULAR=0,SHARED=1,FUSED=1
)(input wire clk,rst,start,
    input wire scrub,input wire [5:0] scrub_addr,
    input wire oil_we,input wire [5:0] oil_addr,input wire [31:0] oil_data,
    input wire coeff_valid,output wire coeff_ready,
    input wire [255:0] coeff_bits,input wire [12:0] coeff_tag,
    output wire mm1_active,mm2_active,output reg done,
    input wire p3_req,input wire [2:0] p3_i,p3_j,
    output wire [255:0] p3_bits);
    localparam integer W=LANES*4;
    // The compute controller consumes a single row at a time. DRAIN gives
    // the final synchronous bank read/MAC/write pipeline time to commit.
    localparam [1:0] IDLE=0,ROW=1,MM2=2,DRAIN=3;
    reg [1:0] state;
    reg [5:0] row_q,expect_col;
    reg expect_p2;
    reg [5:0] lane_q;
    reg [2:0] group_q,mm2_i;
    reg second_term;
    // O cache: a 32-bit word contains the eight scalars of one oil row.
    // One combinational row read, one initialization/scrub write per cycle.
    reg [31:0] oil[0:57];
    always @(posedge clk) begin
        if(scrub && scrub_addr<58) oil[scrub_addr]<=0;
        else if(oil_we) oil[oil_addr]<=oil_data;
    end
    // Current B row. Each packed vector stores all 64 independent polynomials.
    reg [255:0] row_acc[0:7];
    wire [255:0] coeff;
    bitslice_decode decode(.planes(coeff_bits),.nibbles(coeff));

    // MM2 read metadata is delayed one cycle, matching synchronous bank
    // read latency. The MAC uses bank_dout and commits on the following edge.
    reg pending;
    reg [2:0] pend_i,pend_group;
    reg [5:0] pend_lane;
    reg pend_second;
    wire issue=(state==MM2);
    wire computing_mm2=(state==MM2||state==DRAIN);
    wire p2=coeff_tag[12];
    wire [5:0] tag_row=coeff_tag[11:6],tag_col=coeff_tag[5:0];
    wire last_chunk=(int'(lane_q)+LANES==64);
    wire last_group=(int'(group_q)+COLS==8);
    // A P1 word stays in the FIFO during partial-lane/column updates; pop
    // only when the entire word has been consumed. P2 uses one XOR per word.
    assign coeff_ready=(state==ROW)&&(p2||(last_chunk&&last_group));
    assign mm1_active=(state==ROW)&&coeff_valid;
    assign mm2_active=computing_mm2;
    wire [31:0] oil_word=oil[computing_mm2?row_q:tag_col];
    wire [255:0] bank_dout[0:7];
    wire [W-1:0] mac_y[0:COLS-1];
    // When all columns are parallel, physical MAC g always belongs to
    // column g. In that configuration there is NO reason for a run-time
    // crossbar between all eight MACs and all eight accumulators.
    // Likewise, full-width lanes use a complete 256-bit word, not a
    // run-time variable part-select (which can infer a barrel shifter).
    // Share the indexed oil scalar and optional mirrored B read across MACs.
    wire [3:0] mm2_scalar=oil_word[4*pend_i+:4];
    wire [255:0] mirror_b;
    generate if(TRIANGULAR!=0) begin: mirrored_read
        assign mirror_b=row_acc[pend_i];
    end else begin: no_mirror
        assign mirror_b=256'b0;
    end endgenerate
    genvar g;
    generate for(g=0;g<COLS;g=g+1) begin: al
        // Static g offset chooses a different bank for each physical MAC.
        // A reduced geometry time-multiplexes column groups and lane chunks.
        wire [2:0] c;
        if(COLS==8) begin: fixed_column
            // Compile-time column association, not a mux whose select is
            // a register that happens to remain zero in the full geometry.
            assign c=3'(g);
        end else begin: scheduled_column
            assign c=3'((computing_mm2?int'(pend_group):int'(group_q))+g);
        end
        wire [5:0] lane_sel=computing_mm2?pend_lane:lane_q;
        wire [3:0] own_scalar=oil_word[4*c+:4];
        wire mirrored=(TRIANGULAR!=0)&&pend_second;
        wire [3:0] scalar=computing_mm2?
            (mirrored?own_scalar:mm2_scalar):own_scalar;
        wire [255:0] product_arg=computing_mm2?
            (mirrored?mirror_b:row_acc[c]):coeff;
        wire [255:0] accum_arg=computing_mm2?bank_dout[c]:row_acc[c];
        wire [W-1:0] product_chunk,accum_chunk;
        if(LANES==64) begin: fixed_word
            assign product_chunk=product_arg;
            assign accum_chunk=accum_arg;
        end else begin: scheduled_chunk
            // Select one of the legal, aligned chunks. Each candidate is
            // a constant wire slice; no arbitrary bit-offset selection.
            reg [W-1:0] p_selected,a_selected;
            integer h;
            always @* begin
                p_selected=0;a_selected=0;
                for(h=0;h<64/LANES;h=h+1) begin
                    if(lane_sel==6'(h*LANES)) begin
                        p_selected=product_arg[h*W+:W];
                        a_selected=accum_arg[h*W+:W];
                    end
                end
            end
            assign product_chunk=p_selected;
            assign accum_chunk=a_selected;
        end
        gf16_vector_mac #(.LANES(LANES),.SHARED(SHARED),.FUSED(FUSED))
            mac(.s(scalar),.p(product_chunk),.acc(accum_chunk),.y(mac_y[g]));
    end endgenerate

    // Each bank uses its own synchronous read and write signals. Full mode
    // stores 8 words per bank, direct upper mode stores only j+1 words.
    genvar j;
    generate for(j=0;j<8;j=j+1) begin: bank
        localparam integer DEPTH=(TRIANGULAR!=0)?j+1:8;
        // Triangular pass one includes diagonal. Pass two excludes diagonal.
        wire read_group,write_group;
        if(COLS==8) begin: all_columns
            assign read_group=1'b1;
            assign write_group=1'b1;
        end else begin: selected_columns
            // Each bank statically belongs to exactly one legal group.
            assign read_group=(group_q==3'((j/COLS)*COLS));
            assign write_group=(pend_group==3'((j/COLS)*COLS));
        end
        wire read_sel=issue && read_group &&
            ((TRIANGULAR==0)|| (second_term?j>int'(mm2_i):j>=int'(mm2_i)));
        wire write_sel=pending && write_group &&
            ((TRIANGULAR==0)|| (pend_second?j>int'(pend_i):j>=int'(pend_i)));
        // Output can request two banks in parallel, C[i,j] and C[j,i].
        // Direct triangular mode needs only C[i,j].
        wire output_sel=p3_req&&(j==int'(p3_j)||
            ((TRIANGULAR==0)&&j==int'(p3_i)&&p3_i!=p3_j));
        wire [2:0] rd_addr=output_sel?(j==int'(p3_j)?p3_i:p3_j):mm2_i;
        wire scrub_sel=scrub&&int'(scrub_addr)<DEPTH;
        // Bank and destination bit offsets are elaboration constants.
        // The write enable determines whether any RAM entry changes; data
        // therefore need not be selected by write_sel in full-width mode.
        // In narrow mode, preserve all nonselected chunks with local muxes.
        wire [255:0] wr_word;
        for(genvar h=0;h<64/LANES;h=h+1) begin: bank_chunk
            if(LANES==64) begin: whole
                assign wr_word[h*W+:W]=mac_y[j%COLS];
            end else begin: partial
                assign wr_word[h*W+:W]=(pend_lane==6'(h*LANES))?
                    mac_y[j%COLS]:bank_dout[j][h*W+:W];
            end
        end
        accumulator_bank #(.DEPTH(DEPTH)) mem(.clk(clk),.clear_rd(scrub||rst),
            .rd_en(read_sel||output_sel),.rd_addr(rd_addr),.rd_data(bank_dout[j]),
            .wr_en(scrub_sel||write_sel),.wr_addr(scrub_sel?scrub_addr[2:0]:pend_i),
            .wr_data(scrub_sel?256'b0:wr_word));
    end endgenerate
    // Upper(C) preserves diagonal and XORs the mirrored entry exactly once.
    wire [255:0] output_nibbles=bank_dout[p3_j]^
        (((TRIANGULAR==0)&&p3_i!=p3_j)?bank_dout[p3_i]:256'b0);
    bitslice_encode encode(.nibbles(output_nibbles),.planes(p3_bits));

    // A B row is eight separate local registers, each with a static
    // destination. Do NOT write row_acc[variable][variable+:W]: this
    // previously described a general crossbar and huge masked-write network.
    // Reset and drain clear exactly the same row words as before. P2 is
    // directed to a single column by a 3-bit equality comparator.
    for(genvar col=0;col<8;col=col+1) begin: row_storage
        wire local_group;
        if(COLS==8) begin: all_cols
            assign local_group=1'b1;
        end else begin: one_group
            assign local_group=(group_q==3'((col/COLS)*COLS));
        end
        for(genvar chunk=0;chunk<64/LANES;chunk=chunk+1) begin: row_chunk
            wire local_chunk;
            if(LANES==64) begin: all_lanes
                assign local_chunk=1'b1;
            end else begin: one_chunk
                assign local_chunk=(lane_q==6'(chunk*LANES));
            end
            always @(posedge clk) begin
                if(rst||scrub||(state==IDLE&&start)||state==DRAIN)
                    row_acc[col][chunk*W+:W]<=0;
                else if(state==ROW&&coeff_valid) begin
                    if(p2) begin
                        if(tag_col==6'(col))
                            row_acc[col][chunk*W+:W]<=
                                row_acc[col][chunk*W+:W]^coeff[chunk*W+:W];
                    end else if(local_group&&local_chunk)
                        row_acc[col][chunk*W+:W]<=mac_y[col%COLS];
                end
            end
        end
    end

    always @(posedge clk) begin
        if(rst||scrub) begin
            state<=IDLE;row_q<=0;expect_col<=0;expect_p2<=0;
            group_q<=0;lane_q<=0;mm2_i<=0;second_term<=0;
            pending<=0;pend_i<=0;pend_group<=0;pend_lane<=0;pend_second<=0;
            done<=0;
        end else begin
            done<=0;
            // Every accepted synchronous read has exactly one delayed write.
            // No read is issued in DRAIN, letting the last write finish.
            pending<=issue;
            if(issue) begin
                pend_i<=mm2_i;pend_group<=group_q;
                pend_lane<=lane_q;pend_second<=second_term;
            end
            case(state)
                IDLE:if(start) begin
                    row_q<=0;expect_col<=0;expect_p2<=0;
                    group_q<=0;lane_q<=0;
                    state<=ROW;
                end
                ROW:if(coeff_valid) begin
                    if(p2) begin
                        // P2 uses XOR only, one complete packed word per cycle.
                        if(tag_col==7) begin
                            // All eight B[r,j] words are complete.
                            mm2_i<=0;group_q<=0;lane_q<=0;second_term<=0;
                            state<=MM2;
                        end else expect_col<=expect_col+1'b1;
                    end else begin
                        if(last_chunk) begin
                            lane_q<=0;
                            if(last_group) begin
                                group_q<=0;
                                if(expect_col==57) begin expect_col<=0;expect_p2<=1;end
                                else expect_col<=expect_col+1'b1;
                            end else group_q<=3'(int'(group_q)+COLS);
                        end else lane_q<=6'(int'(lane_q)+LANES);
                    end
                end
                MM2:begin
                    // i changes fastest. A repeated (bank,i) address in
                    // another lane chunk is separated by eight issue cycles.
                    if(mm2_i==7) begin
                        mm2_i<=0;
                        if(last_group) begin
                            group_q<=0;
                            if(last_chunk) begin
                                lane_q<=0;
                                if(TRIANGULAR!=0&&!second_term) second_term<=1;
                                else state<=DRAIN;
                            end else lane_q<=6'(int'(lane_q)+LANES);
                        end else group_q<=3'(int'(group_q)+COLS);
                    end else mm2_i<=mm2_i+1'b1;
                end
                DRAIN:begin
                    // At this edge, pending write (if any) is committed.
                    // Only now is the B row no longer needed by the MAC.
                    if(row_q==57) begin done<=1;state<=IDLE;end
                    else begin
                        row_q<=row_q+1'b1;expect_col<=row_q+1'b1;expect_p2<=0;
                        state<=ROW;
                    end
                end
                default:state<=IDLE;
            endcase
        end
    end
    // synthesis translate_off
    initial begin
        assert(LANES>=1&&LANES<=64&&64%LANES==0) else $fatal(1,"invalid LANES");
        assert(COLS>=1&&COLS<=8&&8%COLS==0) else $fatal(1,"invalid COLS");
    end
    always @(posedge clk) if(!rst&&!scrub) begin
        if(state==ROW&&coeff_valid)
            assert(tag_row==row_q&&p2==expect_p2&&tag_col==expect_col)
                else $fatal(1,"coefficient order mismatch");
        if(state==MM2&&pending)
            assert(mm2_i!=pend_i) else $fatal(1,"read/modify/write address collision");
        assert(!(p3_req&&computing_mm2)) else $fatal(1,"output during MM2");
    end
    // synthesis translate_on
endmodule
