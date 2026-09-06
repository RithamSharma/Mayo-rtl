`timescale 1ns/1ps

module tb_gf16_alu;
  import mayo_pkg::*;
  localparam integer M = 8;

  logic clk = 0;
  logic rst_n = 0;
  logic valid, clear_acc;
  logic [2:0] op;
  logic [7:0] exponent;
  logic [M*4-1:0] a, b, result;
  logic result_valid, busy;
  integer x, y, z, lane;
  logic [M*4-1:0] expected, first_mul, second_mul;
  logic [3:0] ma0,ma1,mb0,mb1,mrnd,mc0,mc1;

  always #5 clk = ~clk;

  mayo_gf16_alu #(.M(M)) dut (
    .clk_i(clk), .rst_ni(rst_n), .zeroize_i(1'b0), .valid_i(valid), .op_i(op),
    .clear_acc_i(clear_acc), .exponent_i(exponent), .a_i(a), .b_i(b),
    .result_o(result), .result_valid_o(result_valid), .busy_o(busy)
  );
  gf16_mul_masked u_masked(.a0_i(ma0),.a1_i(ma1),.b0_i(mb0),.b1_i(mb1),
    .random_i(mrnd),.c0_o(mc0),.c1_o(mc1));

  task automatic pulse_op(input logic [2:0] operation, input logic clear);
    begin
      @(negedge clk);
      op = operation;
      clear_acc = clear;
      valid = 1'b1;
      @(negedge clk);
      valid = 1'b0;
      clear_acc = 1'b0;
    end
  endtask

  initial begin
    valid = 0; clear_acc = 0; op = 0; exponent = 0; a = 0; b = 0;
    ma0=0;ma1=0;mb0=0;mb1=0;mrnd=0;

    // Exhaustive algebraic checks for the package implementation.
    for (x = 0; x < 16; x = x + 1) begin
      if (gf16_mul(x[3:0], 4'h0) !== 4'h0) $fatal(1, "a*0 failed");
      if (gf16_mul(x[3:0], 4'h1) !== x[3:0]) $fatal(1, "a*1 failed");
      for (y = 0; y < 16; y = y + 1) begin
        if (gf16_mul(x[3:0], y[3:0]) !== gf16_mul(y[3:0], x[3:0]))
          $fatal(1, "commutativity failed");
        for (z = 0; z < 16; z = z + 1)
          if (gf16_mul(x[3:0], y[3:0] ^ z[3:0]) !==
              (gf16_mul(x[3:0], y[3:0]) ^ gf16_mul(x[3:0], z[3:0])))
            $fatal(1, "distributivity failed");
      end
    end
    for(x=0;x<16;x=x+1)for(y=0;y<16;y=y+1)for(z=0;z<16;z=z+1)begin
      ma0=x[3:0]^z[3:0];ma1=z[3:0];mb0=y[3:0]^4'ha;mb1=4'ha;mrnd=4'h5;#1;
      if((mc0^mc1)!==gf16_mul(x[3:0],y[3:0]))$fatal(1,"masked multiplier failed");
    end

    repeat (2) @(negedge clk);
    rst_n = 1;

    for (lane = 0; lane < M; lane = lane + 1) begin
      a[lane*4 +: 4] = lane + 1;
      b[lane*4 +: 4] = M - lane;
      expected[lane*4 +: 4] = (lane + 1) ^ (M - lane);
    end
    pulse_op(ALU_ADD, 0);
    if (!result_valid || result !== expected) $fatal(1, "vector add failed");

    for (lane = 0; lane < M; lane = lane + 1) begin
      first_mul[lane*4 +: 4] = gf16_mul(a[lane*4 +: 4], b[lane*4 +: 4]);
      expected[lane*4 +: 4] = first_mul[lane*4 +: 4];
    end
    pulse_op(ALU_MAC, 1);
    if (!result_valid || result !== expected) $fatal(1, "MAC clear/load failed");

    for (lane = 0; lane < M; lane = lane + 1) begin
      a[lane*4 +: 4] = lane;
      b[lane*4 +: 4] = 4'h3;
      second_mul[lane*4 +: 4] = gf16_mul(lane[3:0], 4'h3);
      expected[lane*4 +: 4] = first_mul[lane*4 +: 4] ^ second_mul[lane*4 +: 4];
    end
    pulse_op(ALU_BMAC, 0);
    if (!result_valid || result !== expected) $fatal(1, "MAC accumulation failed");

    // Verify one E step: shift plus the three reduction taps from Eq. (14).
    for (lane = 0; lane < M; lane = lane + 1) a[lane*4 +: 4] = lane + 1;
    exponent = 1;
    pulse_op(ALU_EMULSIFY, 0);
    wait (result_valid);
    expected = '0;
    for (lane = 1; lane < M; lane = lane + 1)
      expected[lane*4 +: 4] = lane[3:0];
    expected[0*4 +: 4] = gf16_mul(4'h8, 4'h8);
    expected[2*4 +: 4] = expected[2*4 +: 4] ^ gf16_mul(4'h2, 4'h8);
    expected[3*4 +: 4] = expected[3*4 +: 4] ^ gf16_mul(4'h8, 4'h8);
    if (result !== expected) $fatal(1, "emulsifier step failed: got %h expected %h", result, expected);

    $display("PASS tb_gf16_alu");
    $finish;
  end
endmodule
