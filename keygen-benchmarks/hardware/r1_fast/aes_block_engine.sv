// Elastic block engine with identical interface for iterative and fully pipelined AES.
// Metadata travels with the ciphertext. Ready is meaningful only when round keys
// are complete (the caller enforces this). clear discards all outstanding work.
module aes_block_engine #(
    parameter integer PIPELINED=1,
    parameter integer TAG_W=14
)(input wire clk,rst,clear,
    input wire [1407:0] keys,
    input wire in_valid, output wire in_ready,
    input wire [127:0] in_block, input wire [TAG_W-1:0] in_tag,
    output wire out_valid, input wire out_ready,
    output wire [127:0] out_block, output wire [TAG_W-1:0] out_tag);
    generate if(PIPELINED!=0) begin: pipe
        // Stage zero performs initial AddRoundKey; stages one through ten
        // register the actual AES rounds. There is one valid bit per stage.
        reg [127:0] data[0:10];
        reg [TAG_W-1:0] tags[0:10];
        reg [10:0] valid;
        // One global clock-enable for the elastic pipeline. On a blocked
        // final stage, every stage holds its data, tag and valid bit exactly.
        wire advance=!valid[10]||out_ready;
        assign in_ready=advance;
        assign out_valid=valid[10];
        assign out_block=data[10];assign out_tag=tags[10];
        always @(posedge clk) begin
            if(rst||clear) begin valid[0]<=0;data[0]<=0;tags[0]<=0; end
            else if(advance) begin
                valid[0]<=in_valid;
                if(in_valid) begin data[0]<=in_block^keys[127:0];tags[0]<=in_tag;end
            end
        end
        genvar q;
        for(q=1;q<=10;q=q+1) begin: stage
            wire [127:0] result;
            aes_round round_fn(.state_in(data[q-1]),.key(keys[128*q+:128]),
                .final_round(q==10),.state_out(result));
            always @(posedge clk) begin
                if(rst||clear) begin valid[q]<=0;data[q]<=0;tags[q]<=0;end
                else if(advance) begin
                    valid[q]<=valid[q-1];
                    if(valid[q-1]) begin data[q]<=result;tags[q]<=tags[q-1];end
                end
            end
        end
    end else begin: iterative
        // One round circuit reused ten times. Output held until acknowledged.
        reg [127:0] data;
        reg [TAG_W-1:0] tag;
        reg [3:0] round_q;
        reg busy,valid;
        wire [127:0] result;
        aes_round round_fn(.state_in(data),.key(keys[128*int'(round_q)+:128]),
            .final_round(round_q==10),.state_out(result));
        assign in_ready=!busy&&!valid;
        assign out_valid=valid;assign out_block=data;assign out_tag=tag;
        always @(posedge clk) begin
            if(rst||clear) begin data<=0;tag<=0;round_q<=0;busy<=0;valid<=0;end
            else if(in_valid&&in_ready) begin
                data<=in_block^keys[127:0];tag<=in_tag;round_q<=1;busy<=1;
            end else if(busy) begin
                data<=result;
                if(round_q==10) begin busy<=0;valid<=1;end
                else round_q<=round_q+1'b1;
            end else if(valid&&out_ready) valid<=0;
        end
    end endgenerate
endmodule
