`timescale 1ns/1ps

module tb_mayo_layout_reduce;
  logic clk=0;
  logic rst_n=0;
  always #5 clk=~clk;
  logic [255:0] packed_word;
  logic [255:0] bitsliced;
  logic [255:0] decoded;
  logic reduce_start;
  logic [431:0] polynomial;
  logic [255:0] reduced;
  logic reduce_busy;
  logic reduce_done;
  integer i;
  reg [431:0] expected;

  mayo_bitslice_encode u_enc(.packed_i(packed_word),.bitsliced_o(bitsliced));
  mayo_bitslice_decode u_dec(.bitsliced_i(bitsliced),.packed_o(decoded));
  mayo_poly_reduce u_red(
    .clk_i(clk),.rst_ni(rst_n),.start_i(reduce_start),
    .polynomial_i(polynomial),.reduced_o(reduced),
    .busy_o(reduce_busy),.done_o(reduce_done)
  );

  function automatic [3:0] gf_mul(input [3:0] a,input [3:0] b);
    reg [7:0] p; integer j;
    begin
      p=0;
      for(j=0;j<4;j=j+1) if(b[j]) p=p^({4'b0,a}<<j);
      for(j=7;j>=4;j=j-1) if(p[j]) begin
        p[j]=0;p[j-3]=p[j-3]^1;p[j-4]=p[j-4]^1;
      end
      gf_mul=p[3:0];
    end
  endfunction

  task automatic reduce_once(input integer degree);
    reg [3:0] high;
    begin
      high=expected[4*degree +:4];
      expected[4*(degree-64)+:4]=expected[4*(degree-64)+:4]^gf_mul(high,8);
      expected[4*(degree-64+2)+:4]=expected[4*(degree-64+2)+:4]^gf_mul(high,2);
      expected[4*(degree-64+3)+:4]=expected[4*(degree-64+3)+:4]^gf_mul(high,8);
      expected[4*degree+:4]=0;
    end
  endtask

  initial begin
    reduce_start=0;
    packed_word=256'h0123456789abcdef_fedcba9876543210_0011223344556677_8899aabbccddeeff;
    #1;
    if(decoded!==packed_word) $fatal(1,"bitslice round-trip mismatch");
    polynomial='0;
    for(i=0;i<108;i=i+1) polynomial[4*i +:4]=(i*7+3)&15;
    expected=polynomial;
    for(i=107;i>=64;i=i-1) reduce_once(i);
    repeat(3) @(posedge clk); rst_n=1;
    @(negedge clk);reduce_start=1;
    @(negedge clk);reduce_start=0;
    wait(reduce_done);
    if(reduced!==expected[255:0]) $fatal(1,"polynomial reduction mismatch");
    $display("PASS: Round-1 bitslice layout and f(z) reduction");
    $finish;
  end
endmodule
