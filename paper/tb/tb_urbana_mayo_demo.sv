`timescale 1ns/1ps

module tb_urbana_mayo_demo;
  logic        CLK_100MHZ = 1'b0;
  logic [15:0] SW = 16'h0000;
  logic [1:0]  BTN = 2'b00;
  logic [15:0] LED;

  always #5 CLK_100MHZ = ~CLK_100MHZ;

  urbana_mayo_demo #(.POR_BITS(2)) dut (.*);

  initial begin
    // A=2, B=3, accumulator=4. In GF(16): 4 XOR (2*3) = 2.
    SW = 16'h0432;
    repeat (8) @(posedge CLK_100MHZ);
    BTN[0] = 1'b1;
    repeat (4) @(posedge CLK_100MHZ);
    BTN[0] = 1'b0;
    repeat (6) @(posedge CLK_100MHZ);

    if (LED !== 16'h4322) begin
      $fatal(1, "Urbana demo mismatch: LED=%h expected=4322", LED);
    end

    BTN[1] = 1'b1;
    repeat (4) @(posedge CLK_100MHZ);
    BTN[1] = 1'b0;
    repeat (4) @(posedge CLK_100MHZ);
    if (LED[3:0] !== 4'h0) begin
      $fatal(1, "Urbana reset did not clear result: LED=%h", LED);
    end

    $display("PASS: Urbana board demo control and visible GF(16) result");
    $finish;
  end
endmodule

