`timescale 1ns/1ps
module tb_mayo_verify_core;
  logic clk=0,rst_n=0;always #5 clk=~clk;
  logic msg_we,pk_we,sig_we,start;
  logic [9:0] msg_addr;logic [10:0] pk_addr;logic [8:0] sig_addr;
  logic [7:0] msg_byte,pk_byte,sig_byte;logic busy,done,valid;
  reg [7:0] msg[0:32];reg [7:0] pk[0:1167];reg [7:0] sig[0:320];integer i;
  mayo_verify_core dut(.clk_i(clk),.rst_ni(rst_n),
    .message_we_i(msg_we),.message_addr_i(msg_addr),.message_byte_i(msg_byte),
    .public_key_we_i(pk_we),.public_key_addr_i(pk_addr),.public_key_byte_i(pk_byte),
    .signature_we_i(sig_we),.signature_addr_i(sig_addr),.signature_byte_i(sig_byte),
    .start_i(start),.message_bytes_i(11'd33),.busy_o(busy),.done_o(done),.valid_o(valid));
  initial begin
    $readmemh("vectors/generated/mayo1_kat0_msg.hex",msg);
    $readmemh("vectors/generated/mayo1_kat0_pk.hex",pk);
    $readmemh("vectors/generated/mayo1_kat0_sig.hex",sig);
    msg_we=0;pk_we=0;sig_we=0;start=0;msg_addr=0;pk_addr=0;sig_addr=0;
    repeat(3)@(posedge clk);rst_n=1;
    for(i=0;i<33;i=i+1)begin @(negedge clk);msg_addr=i;msg_byte=msg[i];msg_we=1;end
    @(negedge clk);msg_we=0;
    for(i=0;i<1168;i=i+1)begin @(negedge clk);pk_addr=i;pk_byte=pk[i];pk_we=1;end
    @(negedge clk);pk_we=0;
    for(i=0;i<321;i=i+1)begin @(negedge clk);sig_addr=i;sig_byte=sig[i];sig_we=1;end
    @(negedge clk);sig_we=0;start=1;@(negedge clk);start=0;
    wait(done);if(!valid)$fatal(1,"official MAYO1 KAT signature rejected");
    $display("PASS: complete MAYO1 Verify accepts NIST Round-1 KAT");$finish;
  end
endmodule
