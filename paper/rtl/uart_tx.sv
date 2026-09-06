`timescale 1ns/1ps
module uart_tx #(
  parameter int unsigned CLOCK_HZ=100_000_000,
  parameter int unsigned BAUD=115_200,
  parameter int unsigned CLKS_PER_BIT=CLOCK_HZ/BAUD
)(input logic clk_i,input logic rst_ni,input logic start_i,input logic [7:0]byte_i,output logic tx_o,output logic ready_o);
  typedef enum logic [1:0]{IDLE,START,DATA,STOP}state_e;state_e state_q;
  integer clock_q;logic [2:0]bit_q;logic [7:0]data_q;assign ready_o=(state_q==IDLE);
  always_ff @(posedge clk_i or negedge rst_ni)begin
    if(!rst_ni)begin state_q<=IDLE;clock_q<=0;bit_q<=0;data_q<=0;tx_o<=1;end else case(state_q)
      IDLE:begin tx_o<=1;if(start_i)begin data_q<=byte_i;clock_q<=0;tx_o<=0;state_q<=START;end end
      START:if(clock_q==CLKS_PER_BIT-1)begin clock_q<=0;bit_q<=0;tx_o<=data_q[0];state_q<=DATA;end else clock_q<=clock_q+1;
      DATA:if(clock_q==CLKS_PER_BIT-1)begin clock_q<=0;if(bit_q==7)begin tx_o<=1;state_q<=STOP;end else begin bit_q<=bit_q+1;tx_o<=data_q[bit_q+1];end end else clock_q<=clock_q+1;
      STOP:if(clock_q==CLKS_PER_BIT-1)begin clock_q<=0;state_q<=IDLE;tx_o<=1;end else clock_q<=clock_q+1;
    endcase
  end
endmodule
