`timescale 1ns/1ps
module tb_urbana_mayo_uart_bounds;
  localparam integer CLKS_PER_BIT=10;
  logic clk=0,uart_rx=1;logic uart_tx;logic [1:0]btn=2'b10;logic [15:0]led;
  reg [7:0]response_byte;integer b;
  always #20 clk=~clk;
  urbana_mayo_uart_top #(.OPERATION(2),.UART_BAUD(2_500_000))dut(
    .CLK_100MHZ(clk),.UART_RXD(uart_rx),.UART_TXD(uart_tx),.BTN(btn),.LED(led));
  task automatic send_byte(input [7:0]value);integer i;begin
    uart_rx=0;repeat(CLKS_PER_BIT)@(posedge clk);
    for(i=0;i<8;i=i+1)begin uart_rx=value[i];repeat(CLKS_PER_BIT)@(posedge clk);end
    uart_rx=1;repeat(CLKS_PER_BIT)@(posedge clk);
  end endtask
  task automatic receive_byte(output [7:0]value);integer i;begin
    @(negedge uart_tx);repeat(CLKS_PER_BIT+CLKS_PER_BIT/2)@(posedge clk);
    for(i=0;i<8;i=i+1)begin value[i]=uart_tx;repeat(CLKS_PER_BIT)@(posedge clk);end
  end endtask
  initial begin
    repeat(5)@(posedge clk);btn[1]=0;repeat(5)@(posedge clk);
    send_byte(8'h4d);send_byte(8'h02);send_byte(8'h01);send_byte(8'h04);
    repeat(5)@(posedge clk);
    if(dut.response_success_q!==1'b0||dut.parser_q==4)
      $fatal(1,"oversized message accepted by parser");
    if(led[15:8]!==0)$fatal(1,"received data exposed on LEDs");
    $display("PASS: UART rejects oversized message without exposing input bytes");$finish;
  end
endmodule
