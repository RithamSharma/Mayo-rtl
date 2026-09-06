`timescale 1ns/1ps
module tb_mayo_sign_core;
  logic clk=0,rst_n=0;always #5 clk=~clk;logic msg_we,sk_we,rnd_we,start,out_valid,busy,done,success;
  logic [9:0]msg_addr;logic [4:0]sk_addr,rnd_addr;logic [7:0]msg_byte,sk_byte,rnd_byte,out_byte;
  reg [7:0]msg[0:32],sk[0:23],rnd[0:23],expected[0:320];integer i,out_index;
  mayo_sign_core dut(.clk_i(clk),.rst_ni(rst_n),.message_we_i(msg_we),.message_addr_i(msg_addr),.message_byte_i(msg_byte),
    .secret_key_we_i(sk_we),.secret_key_addr_i(sk_addr),.secret_key_byte_i(sk_byte),.randomizer_we_i(rnd_we),
    .randomizer_addr_i(rnd_addr),.randomizer_byte_i(rnd_byte),.start_i(start),.message_bytes_i(11'd33),
    .out_valid_o(out_valid),.out_ready_i(1'b1),.out_byte_o(out_byte),.busy_o(busy),.done_o(done),.success_o(success));
  initial begin $readmemh("vectors/generated/mayo1_kat0_msg.hex",msg);$readmemh("vectors/generated/mayo1_kat0_sk.hex",sk);
    $readmemh("vectors/generated/mayo1_kat0_randomizer.hex",rnd);$readmemh("vectors/generated/mayo1_kat0_sig.hex",expected);
    msg_we=0;sk_we=0;rnd_we=0;start=0;repeat(3)@(posedge clk);rst_n=1;
    for(i=0;i<33;i=i+1)begin@(negedge clk);msg_we=1;msg_addr=i;msg_byte=msg[i];end @(negedge clk);msg_we=0;
    for(i=0;i<24;i=i+1)begin@(negedge clk);sk_we=1;sk_addr=i;sk_byte=sk[i];rnd_we=1;rnd_addr=i;rnd_byte=rnd[i];end
    @(negedge clk);sk_we=0;rnd_we=0;start=1;@(negedge clk);start=0;out_index=0;
    while(!done)begin@(posedge clk);if(out_valid)begin if(out_byte!==expected[out_index])$fatal(1,"MAYO1 Sign KAT mismatch byte %0d got %02x exp %02x",out_index,out_byte,expected[out_index]);out_index=out_index+1;end end
    if(!success||out_index!=321)$fatal(1,"MAYO1 signing failed or wrong length");
    $display("PASS: complete MAYO1 Sign matches NIST Round-1 KAT");$finish;end
endmodule
