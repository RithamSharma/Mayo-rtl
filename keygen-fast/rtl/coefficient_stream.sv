// Round-1 MAYO1 coefficient producer. Pair tags: {is_p2,row[5:0],col[5:0]}.
// P1 and P2 have independent monotonically increasing numerical counters.
// The two halves of a word always use counter a and a+1, never different words.
module coefficient_stream #(
    parameter integer AES_CORES=2, AES_PIPELINED=1, SHARED_KEYS=1
)(input wire clk,rst,clear,start,
    input wire [127:0] public_seed,
    output wire valid, input wire ready,
    output wire [255:0] word_data, output wire [12:0] word_tag,
    output wire issuing, output wire blocked,
    output wire pair_issued);
    wire key_valid;
    wire [1407:0] keys;
    aes_key_expand expand(.clk(clk),.rst(rst),.clear(clear),.start(start),
        .key(public_seed),.valid(key_valid),.keys(keys));
    reg active,p2;
    reg [5:0] row_q,col_q;
    reg [12:0] p1_ctr,p2_ctr;
    wire [12:0] ctr=p2?p2_ctr:p1_ctr;
    wire [12:0] tag={p2,row_q,col_q};
    // The numeric AES counter is big-endian; byte zero is at the LSB of our bus.
    function automatic [127:0] counter_block(input [12:0] a);
        counter_block={a[7:0],3'b0,a[12:8],112'b0};
    endfunction
    assign issuing=active;
    wire pair_ready,producer_ready;
    assign pair_issued=active&&key_valid&&pair_ready;
    assign blocked=active&&key_valid&&!producer_ready;
    always @(posedge clk) begin
        if(rst||clear) begin
            active<=0;p2<=0;row_q<=0;col_q<=0;p1_ctr<=0;p2_ctr<=3422;
        end else if(start) begin
            active<=1;p2<=0;row_q<=0;col_q<=0;p1_ctr<=0;p2_ctr<=3422;
        end else if(pair_issued) begin
            // Advance a logical matrix position only when its complete pair
            // of counter blocks has entered the encryption subsystem.
            if(p2) begin
                p2_ctr<=p2_ctr+13'd2;
                if(col_q==7) begin
                    if(row_q==57) active<=0;
                    else begin row_q<=row_q+1'b1;col_q<=row_q+1'b1;p2<=0;end
                end else col_q<=col_q+1'b1;
            end else begin
                p1_ctr<=p1_ctr+13'd2;
                if(col_q==57) begin p2<=1;col_q<=0;end
                else col_q<=col_q+1'b1;
            end
        end
    end
    generate if(AES_CORES==2) begin: dual
        wire valid1;
        wire [1407:0] keys1;
        if(SHARED_KEYS!=0) begin: share
            assign valid1=key_valid;assign keys1=keys;
        end else begin: duplicate
            // For an honest ablation, allow two schedules. Synthesis may merge
            // equivalent logic; measure actual netlists rather than assuming.
            aes_key_expand exp1(.clk(clk),.rst(rst),.clear(clear),.start(start),
                .key(public_seed),.valid(valid1),.keys(keys1));
        end
        wire r0,r1,v0,v1;
        wire [127:0] b0,b1;
        wire [13:0] t0,t1;
        wire vi=active&&key_valid&&valid1&&r0&&r1;
        wire ro=ready&&v0&&v1;
        // Both pipelines are identical and always launched as a pair; their
        // valid vectors therefore remain in lockstep even when stalled.
        assign pair_ready=valid1&&r0&&r1;
        assign producer_ready=pair_ready;
        assign valid=v0&&v1;
        assign word_data={b1,b0};assign word_tag=t0[12:0];
        aes_block_engine #(.PIPELINED(AES_PIPELINED)) e0(.clk(clk),.rst(rst),.clear(clear),
            .keys(keys),.in_valid(vi),.in_ready(r0),.in_block(counter_block(ctr)),
            .in_tag({1'b0,tag}),.out_valid(v0),.out_ready(ro),.out_block(b0),.out_tag(t0));
        aes_block_engine #(.PIPELINED(AES_PIPELINED)) e1(.clk(clk),.rst(rst),.clear(clear),
            .keys(keys1),.in_valid(vi),.in_ready(r1),.in_block(counter_block(ctr+13'd1)),
            .in_tag({1'b1,tag}),.out_valid(v1),.out_ready(ro),.out_block(b1),.out_tag(t1));
        // synthesis translate_off
        always @(posedge clk) if(!rst&&!clear) begin
            assert(v0==v1) else $fatal(1,"AES halves lost lockstep");
            if(valid) assert(t0[12:0]==t1[12:0]&&!t0[13]&&t1[13])
                else $fatal(1,"AES block tag mismatch");
        end
        // synthesis translate_on
    end else begin: single
        // The first and second blocks share one engine. A half flag is part
        // of the tag; the scheduler moves on only when the second is accepted.
        reg half_issue,half_saved;
        reg [127:0] first;
        reg [12:0] first_tag;
        wire br,bv;
        wire [127:0] bo;
        wire [13:0] bt;
        wire bi=active&&key_valid;
        wire accept=bi&&br;
        wire take=bv&&(bt[13]?ready:!half_saved);
        assign pair_ready=br&&half_issue;
        assign producer_ready=br;
        assign valid=bv&&bt[13]&&half_saved;
        assign word_data={bo,first};assign word_tag=bt[12:0];
        aes_block_engine #(.PIPELINED(AES_PIPELINED)) engine(.clk(clk),.rst(rst),.clear(clear),
            .keys(keys),.in_valid(bi),.in_ready(br),
            .in_block(counter_block(ctr+13'(half_issue))),.in_tag({half_issue,tag}),
            .out_valid(bv),.out_ready(bt[13]?(ready&&half_saved):!half_saved),.out_block(bo),.out_tag(bt));
        always @(posedge clk) begin
            if(rst||clear) begin half_issue<=0;half_saved<=0;first<=0;first_tag<=0;end
            else begin
                if(accept) half_issue<=!half_issue;
                if(take) begin
                    if(!bt[13]) begin first<=bo;first_tag<=bt[12:0];half_saved<=1;end
                    else half_saved<=0;
                end
            end
        end
        // synthesis translate_off
        always @(posedge clk) if(!rst&&!clear&&bv&&bt[13])
            assert(half_saved&&first_tag==bt[12:0]) else $fatal(1,"single AES half mismatch");
        // synthesis translate_on
    end endgenerate
endmodule
