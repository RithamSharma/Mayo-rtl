// High-throughput Round-1 MAYO1 CompactKeyGen, seed-injected core.
// Output protocol matches the preserved baseline: 1168 public bytes, then
// 24 private bytes. A transaction starts at start&&ready, ends at out_last
// handshake, and done/ready are asserted only after deterministic scrub.
// No entropy source, signing, verification or board-specific I/O.
module mayo_keygen_fast_top #(
    parameter integer LANES=64,COLS=8,
    parameter integer AES_CORES=2,AES_PIPELINED=1,SHARED_KEYS=1,
    parameter integer TRIANGULAR=0,SHARED=1,FUSED=1,
    parameter integer FIFO_DEPTH=4,COUNTERS=1,PREFETCH=0
)(input wire clk,rst,start,input wire [191:0] seed,
    output wire ready,output wire out_valid,input wire out_ready,
    output reg [7:0] out_data,output wire out_secret,out_last,
    output reg done,
    output reg [31:0] cycles,aes_cycles,mm1_cycles,mm2_cycles,stall_cycles,
    output reg [31:0] producer_stall_cycles);
    // Sequential control only for transaction boundaries, not AES round
    // execution or matrix micro-operations. Those have their own controllers.
    localparam [3:0] SCRUB=0,IDLE=1,HASH_START=2,HASH_WAIT=3,LOAD_OIL=4,
        COMPUTE_START=5,RUN=6,PK_SEED=7,P3_READ=8,P3_CAPTURE=9,PK_WORD=10,SK=11;
    reg [3:0] state;
    reg finishing;
    reg [191:0] seed_q;
    reg [127:0] seed_pk;
    reg [5:0] load_row,scrub_addr;
    reg [2:0] out_i,out_j;
    reg [5:0] byte_q;
    reg [255:0] out_word;
    reg aes_finished;
    wire scrub=state==SCRUB;
    wire hash_done,hash_busy;
    wire [1983:0] expanded;
    shake256_seed hash(.clk(clk),.rst(rst),.start(state==HASH_START),
        .clear(scrub||(state==LOAD_OIL&&load_row==57)),
        .seed(seed_q),.busy(hash_busy),.done(hash_done),.expanded(expanded));

    // The producer is independent from the matrix engine. At most 11
    // AES pipeline pairs plus FIFO_DEPTH complete words are outstanding.
    wire prod_valid,prod_ready,prod_issuing,prod_blocked,pair_issued;
    wire [255:0] prod_word;
    wire [12:0] prod_tag;
    coefficient_stream #(.AES_CORES(AES_CORES),.AES_PIPELINED(AES_PIPELINED),.SHARED_KEYS(SHARED_KEYS))
        producer(.clk(clk),.rst(rst),.clear(scrub),.start(state==COMPUTE_START),
        .public_seed(seed_pk),.valid(prod_valid),.ready(prod_ready),
        .word_data(prod_word),.word_tag(prod_tag),.issuing(prod_issuing),
        .blocked(prod_blocked),.pair_issued(pair_issued));
    wire fifo_valid,fifo_ready;
    wire [268:0] fifo_data;
    stream_fifo #(.WIDTH(269),.DEPTH(FIFO_DEPTH)) fifo(.clk(clk),.rst(rst),.clear(scrub),
        .in_valid(prod_valid),.in_ready(prod_ready),.in_data({prod_tag,prod_word}),
        .out_valid(fifo_valid),.out_ready(fifo_ready),.out_data(fifo_data));

    // Matrix engine uses synchronous independent banks and a shared vector
    // ALU array. One oil row is loaded per clock directly from SHAKE output.
    wire matrix_done,mm1_active,mm2_active;
    wire [255:0] p3_bits;
    // Optional output prefetch: use the otherwise idle bank read port while
    // the last two bytes of the preceding word are serialized. The bank
    // output remains stable across arbitrary downstream stalls. A read is
    // issued only when byte 30 (or public-seed byte 14) is accepted.
    wire last_p3=(out_i==7&&out_j==7);
    wire [2:0] next_i=(out_j==7)?out_i+1'b1:out_i;
    wire [2:0] next_j=(out_j==7)?out_i+1'b1:out_j+1'b1;
    wire prefetch_next=(PREFETCH!=0)&&state==PK_WORD&&byte_q>=30&&!last_p3;
    wire bank_req=(state==P3_READ)||
        ((PREFETCH!=0)&&out_ready&&
        ((state==PK_SEED&&byte_q==14)||(prefetch_next&&byte_q==30)));
    wire [2:0] bank_i=prefetch_next?next_i:out_i;
    wire [2:0] bank_j=prefetch_next?next_j:out_j;
    mayo_matrix_engine #(.LANES(LANES),.COLS(COLS),.TRIANGULAR(TRIANGULAR),.SHARED(SHARED),.FUSED(FUSED))
        matrix(.clk(clk),.rst(rst),.start(state==COMPUTE_START),
        .scrub(scrub),.scrub_addr(scrub_addr),
        .oil_we(state==LOAD_OIL),.oil_addr(load_row),.oil_data(expanded[128+32*int'(load_row)+:32]),
        .coeff_valid(fifo_valid),.coeff_ready(fifo_ready),.coeff_bits(fifo_data[255:0]),
        .coeff_tag(fifo_data[268:256]),.mm1_active(mm1_active),.mm2_active(mm2_active),.done(matrix_done),
        .p3_req(bank_req),.p3_i(bank_i),.p3_j(bank_j),.p3_bits(p3_bits));

    // Output is stable whenever out_valid is high and out_ready is low.
    assign ready=state==IDLE;
    assign out_valid=(state==PK_SEED||state==PK_WORD||state==SK);
    assign out_secret=state==SK;
    assign out_last=state==SK&&byte_q==23;
    always @* begin
        out_data=0;
        case(state)
            PK_SEED:out_data=seed_pk[8*int'(byte_q)+:8];
            PK_WORD:out_data=out_word[8*int'(byte_q)+:8];
            SK:out_data=seed_q[8*int'(byte_q)+:8];
            default:out_data=0;
        endcase
    end

    always @(posedge clk) begin
        if(rst) begin
            state<=SCRUB;finishing<=0;done<=0;seed_q<=0;seed_pk<=0;
            load_row<=0;scrub_addr<=0;out_i<=0;out_j<=0;byte_q<=0;
            out_word<=0;aes_finished<=0;
            cycles<=0;aes_cycles<=0;mm1_cycles<=0;mm2_cycles<=0;
            stall_cycles<=0;producer_stall_cycles<=0;
        end else begin
            done<=0;
            if(COUNTERS!=0) begin
                // Elapsed cycles and active phase counters are DIFFERENT:
                // AES and matrix compute overlap. Do not sum phase counters.
                if(state!=IDLE&&!scrub) cycles<=cycles+1;
                if(state==RUN&&!aes_finished) aes_cycles<=aes_cycles+1;
                if(mm1_active) mm1_cycles<=mm1_cycles+1;
                if(mm2_active) mm2_cycles<=mm2_cycles+1;
                if(out_valid&&!out_ready) stall_cycles<=stall_cycles+1;
                if(prod_blocked) producer_stall_cycles<=producer_stall_cycles+1;
            end
            if(prod_valid&&prod_ready&&prod_tag=={1'b1,6'd57,6'd7})
                aes_finished<=1;
            case(state)
                SCRUB:begin
                    // Wipe secret seed, public seed, output and internal core
                    // state. O and C memories are scrubbed one address/edge.
                    seed_q<=0;seed_pk<=0;out_word<=0;aes_finished<=0;
                    if(scrub_addr==57) begin
                        state<=IDLE;done<=finishing;finishing<=0;scrub_addr<=0;
                    end else scrub_addr<=scrub_addr+1'b1;
                end
                IDLE:if(start) begin
                    seed_q<=seed;cycles<=0;aes_cycles<=0;mm1_cycles<=0;
                    mm2_cycles<=0;stall_cycles<=0;producer_stall_cycles<=0;
                    state<=HASH_START;
                end
                HASH_START:state<=HASH_WAIT;
                HASH_WAIT:if(hash_done) begin
                    seed_pk<=expanded[127:0];load_row<=0;state<=LOAD_OIL;
                end
                LOAD_OIL:begin
                    // DMA-like sequential load: avoids a second wide copy of O.
                    if(load_row==57) state<=COMPUTE_START;
                    else load_row<=load_row+1'b1;
                end
                COMPUTE_START:state<=RUN;
                RUN:if(matrix_done) begin
                    // Final bank write committed before matrix_done.
                    out_i<=0;out_j<=0;byte_q<=0;state<=PK_SEED;
                end
                PK_SEED:if(out_ready) begin
                    if(byte_q==15) begin
                        byte_q<=0;
                        // The read on acceptance of byte 14 has completed.
                        if(PREFETCH!=0) begin out_word<=p3_bits;state<=PK_WORD;end
                        else state<=P3_READ;
                    end
                    else byte_q<=byte_q+1'b1;
                end
                P3_READ:state<=P3_CAPTURE; // one synchronous read request
                P3_CAPTURE:begin out_word<=p3_bits;state<=PK_WORD;end
                PK_WORD:if(out_ready) begin
                    if(byte_q==31) begin
                        byte_q<=0;
                        if(last_p3) state<=SK;
                        else begin
                            out_i<=next_i;out_j<=next_j;
                            // On byte 31, the prefetched synchronous read
                            // is stable, even if byte 31 was held by a stall.
                            if(PREFETCH!=0) begin out_word<=p3_bits;state<=PK_WORD;end
                            else state<=P3_READ;
                        end
                    end else byte_q<=byte_q+1'b1;
                end
                SK:if(out_ready) begin
                    if(byte_q==23) begin finishing<=1;scrub_addr<=0;state<=SCRUB;end
                    else byte_q<=byte_q+1'b1;
                end
                default:begin finishing<=0;scrub_addr<=0;state<=SCRUB;end
            endcase
        end
    end
    // Synthesis-safe default geometry; invalid test configurations fail early.
    // synthesis translate_off
    initial begin
        assert(AES_CORES==1||AES_CORES==2) else $fatal(1,"AES_CORES");
        assert(PREFETCH==0||PREFETCH==1) else $fatal(1,"PREFETCH");
        assert(FIFO_DEPTH>=1) else $fatal(1,"FIFO_DEPTH");
        assert(AES_PIPELINED==0||AES_PIPELINED==1) else $fatal(1,"AES_PIPELINED");
        assert(SHARED_KEYS==0||SHARED_KEYS==1) else $fatal(1,"SHARED_KEYS");
        assert(TRIANGULAR==0||TRIANGULAR==1) else $fatal(1,"TRIANGULAR");
    end
    reg was_stalled;
    reg [9:0] prev_output;
    always @(posedge clk) begin
        if(rst) begin was_stalled<=0;prev_output<=0;end
        else begin
            if(was_stalled) assert(out_valid&&{out_secret,out_last,out_data}==prev_output)
                else $fatal(1,"output changed under backpressure");
            if(matrix_done) assert(aes_finished&&!fifo_valid&&!prod_valid)
                else $fatal(1,"matrix completed while coefficients remain");
            was_stalled<=out_valid&&!out_ready;
            prev_output<={out_secret,out_last,out_data};
        end
    end
    // synthesis translate_on
endmodule
