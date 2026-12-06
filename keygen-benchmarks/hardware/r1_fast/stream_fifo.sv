// Small synchronous ready/valid FIFO. Memory contains public AES coefficients
// and public tags only; clear invalidates every entry via occupancy/pointers.
// Simultaneous pop/push is legal even at full occupancy.
module stream_fifo #(
    parameter integer WIDTH=269, DEPTH=4,
    parameter integer AW=(DEPTH<=1?1:$clog2(DEPTH))
)(input wire clk,rst,clear,
    input wire in_valid,output wire in_ready,input wire [WIDTH-1:0] in_data,
    output wire out_valid,input wire out_ready,output wire [WIDTH-1:0] out_data);
    reg [WIDTH-1:0] mem[0:DEPTH-1];
    reg [AW-1:0] rd,wr;
    reg [AW:0] count;
    wire pop=out_valid&&out_ready;
    wire push=in_valid&&in_ready;
    assign out_valid=count!=0;
    assign in_ready=(int'(count)<DEPTH)||pop;
    assign out_data=mem[rd];
    always @(posedge clk) begin
        if(rst||clear) begin rd<=0;wr<=0;count<=0;end
        else begin
            if(push) begin
                mem[wr]<=in_data;
                wr<=(int'(wr)==DEPTH-1)?0:wr+1'b1;
            end
            if(pop) rd<=(int'(rd)==DEPTH-1)?0:rd+1'b1;
            case({push,pop})
                2'b10:count<=count+1'b1;
                2'b01:count<=count-1'b1;
                default:count<=count;
            endcase
        end
    end
    // synthesis translate_off
    always @(posedge clk) if(!rst&&!clear)
        assert(int'(count)<=DEPTH) else $fatal(1,"FIFO overflow");
    // synthesis translate_on
endmodule
