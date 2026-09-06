`timescale 1ns/1ps
module tb_urbana_mayo_uart_verify;
  localparam integer CLKS_PER_BIT=10;
  logic clk=0,uart_rx=1;logic uart_tx;logic [1:0]btn=2'b10;logic [15:0]led;
  reg [7:0]msg[0:32];reg [7:0]pk[0:1167];reg [7:0]sig[0:320];
  integer i;reg [7:0]response_byte;
  always #20 clk=~clk;
  urbana_mayo_uart_top #(.OPERATION(3),.UART_BAUD(2_500_000))dut(
    .CLK_100MHZ(clk),.UART_RXD(uart_rx),.UART_TXD(uart_tx),.BTN(btn),.LED(led));

  task automatic send_byte(input [7:0]value);
    integer bit_index;
    begin
      uart_rx=0;repeat(CLKS_PER_BIT)@(posedge clk);
      for(bit_index=0;bit_index<8;bit_index=bit_index+1)begin
        uart_rx=value[bit_index];repeat(CLKS_PER_BIT)@(posedge clk);
      end
      uart_rx=1;repeat(CLKS_PER_BIT)@(posedge clk);
    end
  endtask

  task automatic receive_byte(output [7:0]value);
    integer bit_index;
    begin
      @(negedge uart_tx);repeat(CLKS_PER_BIT+CLKS_PER_BIT/2)@(posedge clk);
      for(bit_index=0;bit_index<8;bit_index=bit_index+1)begin
        value[bit_index]=uart_tx;repeat(CLKS_PER_BIT)@(posedge clk);
      end
      if(!uart_tx)$fatal(1,"UART response has invalid stop bit");
    end
  endtask

  initial begin
    $readmemh("vectors/generated/mayo1_kat0_msg.hex",msg);
    $readmemh("vectors/generated/mayo1_kat0_pk.hex",pk);
    $readmemh("vectors/generated/mayo1_kat0_sig.hex",sig);
    repeat(5)@(posedge clk);btn[1]=0;repeat(5)@(posedge clk);
    send_byte(8'h4d);send_byte(8'h03);send_byte(8'd33);send_byte(8'd0);
    for(i=0;i<33;i=i+1)send_byte(msg[i]);
    for(i=0;i<1168;i=i+1)send_byte(pk[i]);
    for(i=0;i<321;i=i+1)send_byte(sig[i]);
    receive_byte(response_byte);if(response_byte!==8'ha5)$fatal(1,"bad response magic %02x",response_byte);
    receive_byte(response_byte);if(response_byte!==8'h01)$fatal(1,"official KAT rejected over UART");
    $display("PASS: Urbana UART wrapper accepts official MAYO1 Verify KAT");$finish;
  end
endmodule
