`timescale 1ns/1ps

module tb_mayo_support;
  logic clk = 1'b0;
  logic rst_n = 1'b0;
  always #5 clk = ~clk;

  logic emul_start;
  logic [5:0] exponent;
  logic [255:0] emul_in;
  logic [255:0] emul_out;
  logic emul_busy;
  logic emul_done;
  logic [4*3*5-1:0] matrix_in;
  logic [4*3*5-1:0] matrix_out;

  mayo_emulsifier u_emul (
    .clk_i(clk), .rst_ni(rst_n), .start_i(emul_start),
    .exponent_i(exponent), .vector_i(emul_in), .vector_o(emul_out),
    .busy_o(emul_busy), .done_o(emul_done)
  );

  gf16_matrix_transpose #(.ROWS(3), .COLS(5)) u_transpose (
    .matrix_i(matrix_in), .matrix_o(matrix_out)
  );

  function automatic [3:0] gf_mul(input [3:0] a, input [3:0] b);
    reg [7:0] p;
    integer i;
    begin
      p = 0;
      for (i = 0; i < 4; i = i + 1)
        if (b[i]) p = p ^ ({4'b0,a} << i);
      for (i = 7; i >= 4; i = i - 1)
        if (p[i]) begin p[i]=0; p[i-3]=p[i-3]^1; p[i-4]=p[i-4]^1; end
      gf_mul = p[3:0];
    end
  endfunction

  function automatic [255:0] emul_once(input [255:0] value);
    reg [255:0] shifted;
    reg [3:0] top;
    integer i;
    begin
      shifted = 0;
      top = value[255:252];
      for (i = 1; i < 64; i = i + 1)
        shifted[4*i +: 4] = value[4*(i-1) +: 4];
      shifted[3:0]   = gf_mul(top, 4'h8);
      shifted[11:8]  = shifted[11:8] ^ gf_mul(top, 4'h2);
      shifted[15:12] = shifted[15:12] ^ gf_mul(top, 4'h8);
      emul_once = shifted;
    end
  endfunction

  integer i;
  reg [255:0] expected;
  initial begin
    emul_start = 0;
    exponent = 0;
    emul_in = 0;
    matrix_in = 0;
    repeat (3) @(posedge clk);
    rst_n = 1;

    for (i = 0; i < 15; i = i + 1)
      matrix_in[4*i +: 4] = i[3:0];
    #1;
    for (i = 0; i < 15; i = i + 1)
      if (matrix_out[4*i +: 4] !== matrix_in[4*((i%3)*5+(i/3)) +: 4])
        $fatal(1, "transpose mismatch at element %0d", i);

    emul_in = 0;
    emul_in[255:252] = 4'h1;
    exponent = 6'd1;
    expected = emul_once(emul_in);
    @(negedge clk); emul_start = 1;
    @(negedge clk); emul_start = 0;
    wait (emul_done);
    if (emul_out !== expected) $fatal(1, "emulsifier exponent-one mismatch");

    emul_in = 256'h0123456789abcdef_fedcba9876543210_0011223344556677_8899aabbccddeeff;
    exponent = 6'd45;
    expected = emul_in;
    for (i = 0; i < 45; i = i + 1) expected = emul_once(expected);
    @(negedge clk); emul_start = 1;
    @(negedge clk); emul_start = 0;
    wait (emul_done);
    if (emul_out !== expected) $fatal(1, "emulsifier exponent-45 mismatch");

    $display("PASS: matrix transpose and MAYO1 emulsifier");
    $finish;
  end
endmodule
