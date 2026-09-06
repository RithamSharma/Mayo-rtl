`timescale 1ns/1ps
module uart_rx #(
  parameter int unsigned CLOCK_HZ=100_000_000,
  parameter int unsigned BAUD=115_200,
  parameter int unsigned CLKS_PER_BIT=CLOCK_HZ/BAUD
)(input logic clk_i,input logic rst_ni,input logic rx_i,output logic valid_o,output logic [7:0] byte_o);
  typedef enum logic [1:0]{IDLE,START,DATA,STOP}state_e;state_e state_q;
  logic rx_meta,rx_sync;integer clock_q;logic [2:0] bit_q;logic [7:0] data_q;
  always_ff @(posedge clk_i or negedge rst_ni)begin
    if(!rst_ni)begin rx_meta<=1;rx_sync<=1;state_q<=IDLE;clock_q<=0;bit_q<=0;data_q<=0;valid_o<=0;byte_o<=0;end
    else begin rx_meta<=rx_i;rx_sync<=rx_meta;valid_o<=0;
      case(state_q)
        IDLE:if(!rx_sync)begin clock_q<=0;state_q<=START;end
        START:if(clock_q==(CLKS_PER_BIT-1)/2)begin clock_q<=0;if(!rx_sync)begin bit_q<=0;state_q<=DATA;end else state_q<=IDLE;end else clock_q<=clock_q+1;
        DATA:if(clock_q==CLKS_PER_BIT-1)begin clock_q<=0;data_q[bit_q]<=rx_sync;if(bit_q==7)state_q<=STOP;else bit_q<=bit_q+1;end else clock_q<=clock_q+1;
        STOP:if(clock_q==CLKS_PER_BIT-1)begin clock_q<=0;state_q<=IDLE;if(rx_sync)begin byte_o<=data_q;valid_o<=1;end end else clock_q<=clock_q+1;
      endcase
    end
  end
endmodule
