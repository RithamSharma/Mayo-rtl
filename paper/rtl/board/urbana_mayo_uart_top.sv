`timescale 1ns/1ps

// UART board shell. Build OPERATION=1/2/3 for KeyGen/Sign/Verify respectively.
// Request: 4d, command, message_length_le16, payload. Response: a5, status,
// followed by the operation output (none for Verify).
module urbana_mayo_uart_top #(
  parameter integer OPERATION=3,
  parameter integer UART_BAUD=115_200
)(input logic CLK_100MHZ,input logic UART_RXD,output logic UART_TXD,input logic [1:0]BTN,output logic [15:0]LED);
  // The crypto datapath has long GF(16) XOR paths.  Generate a genuine 25 MHz
  // global clock rather than pretending that the 100 MHz input is slower in
  // the constraints.  Keeping UART, parser, and core on this one clock also
  // avoids clock-domain-crossing hazards.
  logic clk_fb_raw,clk_fb,clk_25_raw,clk_25,clock_locked,rst_n,async_reset_n;
  logic [1:0] reset_sync_q;
`ifdef SYNTHESIS
  MMCME2_BASE #(
    .BANDWIDTH("OPTIMIZED"),.CLKFBOUT_MULT_F(10.0),.CLKIN1_PERIOD(10.0),
    .CLKOUT0_DIVIDE_F(40.0),.DIVCLK_DIVIDE(1),.STARTUP_WAIT("FALSE")
  )u_clock_mmcm(
    .CLKIN1(CLK_100MHZ),.CLKFBIN(clk_fb),.RST(BTN[1]),.PWRDWN(1'b0),
    .CLKFBOUT(clk_fb_raw),.CLKOUT0(clk_25_raw),.LOCKED(clock_locked)
  );
  BUFG u_clock_feedback(.I(clk_fb_raw),.O(clk_fb));
  BUFG u_clock_global(.I(clk_25_raw),.O(clk_25));
`else
  // Portable elaboration model used by lint and UART-level simulation.
  assign clk_25=CLK_100MHZ;
  assign clock_locked=1'b1;
`endif
  assign async_reset_n=clock_locked&~BTN[1];
  // Asynchronous assertion, synchronous deassertion in the generated domain.
  always_ff @(posedge clk_25 or negedge async_reset_n) begin
    if(!async_reset_n)reset_sync_q<=2'b00;
    else reset_sync_q<={reset_sync_q[0],1'b1};
  end
  assign rst_n=reset_sync_q[1];
  logic rx_valid;logic [7:0]rx_byte;logic tx_start,tx_ready;logic [7:0]tx_byte;
  uart_rx #(.CLOCK_HZ(25_000_000),.BAUD(UART_BAUD))u_rx(.clk_i(clk_25),.rst_ni(rst_n),.rx_i(UART_RXD),.valid_o(rx_valid),.byte_o(rx_byte));
  uart_tx #(.CLOCK_HZ(25_000_000),.BAUD(UART_BAUD))u_tx(.clk_i(clk_25),.rst_ni(rst_n),.start_i(tx_start),.byte_i(tx_byte),.tx_o(UART_TXD),.ready_o(tx_ready));

  typedef enum logic [3:0]{P_MAGIC,P_COMMAND,P_LEN0,P_LEN1,P_PAYLOAD,P_START,P_WAIT,P_RESP0,P_RESP1,P_STREAM,P_DRAIN}parser_e;
  parser_e parser_q;integer payload_index_q;logic [15:0]message_length_q;logic command_ok_q,response_success_q;
  logic core_start,core_busy,core_done,core_success,core_out_valid,core_out_ready;logic [7:0]core_out_byte;
  logic msg_we,sk_we,rnd_we,pk_we,sig_we;logic [9:0]msg_addr;logic [4:0]sk_addr,rnd_addr;logic [10:0]pk_addr;logic [8:0]sig_addr;
  logic [7:0]write_byte;logic [191:0]keygen_seed;

  generate if(OPERATION==1)begin:g_keygen
    mayo_keygen_core u_core(.clk_i(clk_25),.rst_ni(rst_n),.start_i(core_start),.seed_sk_i(keygen_seed),
      .out_valid_o(core_out_valid),.out_ready_i(core_out_ready),.out_byte_o(core_out_byte),.busy_o(core_busy),.done_o(core_done));
    assign core_success=1'b1;
  end else if(OPERATION==2)begin:g_sign
    mayo_sign_core u_core(.clk_i(clk_25),.rst_ni(rst_n),.message_we_i(msg_we),.message_addr_i(msg_addr),.message_byte_i(write_byte),
      .secret_key_we_i(sk_we),.secret_key_addr_i(sk_addr),.secret_key_byte_i(write_byte),.randomizer_we_i(rnd_we),
      .randomizer_addr_i(rnd_addr),.randomizer_byte_i(write_byte),.start_i(core_start),.message_bytes_i(message_length_q[10:0]),
      .out_valid_o(core_out_valid),.out_ready_i(core_out_ready),.out_byte_o(core_out_byte),.busy_o(core_busy),.done_o(core_done),.success_o(core_success));
  end else begin:g_verify
    mayo_verify_core u_core(.clk_i(clk_25),.rst_ni(rst_n),.message_we_i(msg_we),.message_addr_i(msg_addr),.message_byte_i(write_byte),
      .public_key_we_i(pk_we),.public_key_addr_i(pk_addr),.public_key_byte_i(write_byte),.signature_we_i(sig_we),
      .signature_addr_i(sig_addr),.signature_byte_i(write_byte),.start_i(core_start),.message_bytes_i(message_length_q[10:0]),
      .busy_o(core_busy),.done_o(core_done),.valid_o(core_success));
    assign core_out_valid=1'b0;assign core_out_byte=8'h00;
  end endgenerate

  always_comb begin
    tx_start=0;tx_byte=0;core_out_ready=0;
    if(parser_q==P_RESP0&&tx_ready)begin tx_start=1;tx_byte=8'ha5;end
    else if(parser_q==P_RESP1&&tx_ready)begin tx_start=1;tx_byte={7'd0,response_success_q};end
    else if(parser_q==P_STREAM&&tx_ready&&core_out_valid)begin tx_start=1;tx_byte=core_out_byte;core_out_ready=1;end
  end
  // Never expose received key/message bytes on board-visible outputs.
  always_comb LED={12'd0,response_success_q,core_done,core_busy,(parser_q==P_MAGIC)};

  always_ff @(posedge clk_25 or negedge rst_n)begin
    if(!rst_n)begin parser_q<=P_MAGIC;payload_index_q<=0;message_length_q<=0;command_ok_q<=0;response_success_q<=0;
      core_start<=0;msg_we<=0;sk_we<=0;rnd_we<=0;pk_we<=0;sig_we<=0;keygen_seed<=0;write_byte<=0;
      msg_addr<=0;sk_addr<=0;rnd_addr<=0;pk_addr<=0;sig_addr<=0;end else begin
      core_start<=0;msg_we<=0;sk_we<=0;rnd_we<=0;pk_we<=0;sig_we<=0;
      case(parser_q)
        P_MAGIC:if(rx_valid&&rx_byte==8'h4d)parser_q<=P_COMMAND;
        P_COMMAND:if(rx_valid)begin command_ok_q<=(rx_byte==OPERATION);parser_q<=P_LEN0;end
        P_LEN0:if(rx_valid)begin message_length_q[7:0]<=rx_byte;parser_q<=P_LEN1;end
        P_LEN1:if(rx_valid)begin message_length_q[15:8]<=rx_byte;payload_index_q<=0;
          if(!command_ok_q||({rx_byte,message_length_q[7:0]}>16'd1024)||
             (OPERATION==1&&{rx_byte,message_length_q[7:0]}!=0))begin
            response_success_q<=0;parser_q<=P_RESP0;
          end else parser_q<=P_PAYLOAD;end
        P_PAYLOAD:if(rx_valid)begin write_byte<=rx_byte;
          if(OPERATION==1)keygen_seed[8*payload_index_q+:8]<=rx_byte;
          else if(OPERATION==2)begin
            if(payload_index_q<message_length_q)begin msg_we<=1;msg_addr<=payload_index_q;end
            else if(payload_index_q<message_length_q+24)begin sk_we<=1;sk_addr<=payload_index_q-message_length_q;end
            else begin rnd_we<=1;rnd_addr<=payload_index_q-message_length_q-24;end
          end else begin
            if(payload_index_q<message_length_q)begin msg_we<=1;msg_addr<=payload_index_q;end
            else if(payload_index_q<message_length_q+1168)begin pk_we<=1;pk_addr<=payload_index_q-message_length_q;end
            else begin sig_we<=1;sig_addr<=payload_index_q-message_length_q-1168;end
          end
          if((OPERATION==1&&payload_index_q==23)||(OPERATION==2&&payload_index_q==message_length_q+47)||
             (OPERATION==3&&payload_index_q==message_length_q+1488))parser_q<=P_START;else payload_index_q<=payload_index_q+1;
        end
        P_START:begin core_start<=1;parser_q<=P_WAIT;end
        P_WAIT:if(core_done||core_out_valid)begin response_success_q<=core_success;parser_q<=P_RESP0;end
        P_RESP0:if(tx_ready)parser_q<=P_RESP1;
        P_RESP1:if(tx_ready)begin if(OPERATION==3||!response_success_q)parser_q<=P_DRAIN;else parser_q<=P_STREAM;end
        P_STREAM:if(core_done)parser_q<=P_DRAIN;
        P_DRAIN:if(tx_ready)parser_q<=P_MAGIC;
        default:parser_q<=P_MAGIC;
      endcase
    end
  end
endmodule
