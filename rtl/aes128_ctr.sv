`timescale 1ns/1ps
// Constant-latency AES-128-CTR block generator.  Counter blocks are incremented
// as a 128-bit big-endian integer after every accepted request.
module aes128_ctr (
  input  logic         clk_i,
  input  logic         rst_ni,
  input  logic         zeroize_i,
  input  logic         init_i,
  input  logic [127:0] key_i,
  input  logic [127:0] counter_i,
  input  logic         next_i,
  output logic         ready_o,
  output logic [127:0] stream_o,
  output logic         stream_valid_o,
  output logic [127:0] counter_o,
  output logic         fault_o
);
  logic [127:0] key_q, counter_q;
  logic aes_start, aes_busy, aes_done;
  logic aes_fault;
  logic [127:0] aes_block;

  assign ready_o = !aes_busy;
  assign aes_start = next_i && ready_o;
  assign counter_o = counter_q;
  assign fault_o = aes_fault;

  aes128_encrypt u_encrypt (
    .clk_i, .rst_ni, .zeroize_i, .start_i(aes_start), .key_i(key_q),
    .block_i(counter_q), .block_o(aes_block), .busy_o(aes_busy),
    .done_o(aes_done),.fault_o(aes_fault)
  );

  always_ff @(posedge clk_i or negedge rst_ni) begin
    if (!rst_ni) begin
      key_q <= '0; counter_q <= '0; stream_o <= '0; stream_valid_o <= 1'b0;
    end else begin
      stream_valid_o <= 1'b0;
      if(zeroize_i) begin key_q<='0;counter_q<='0;stream_o<='0;end
      else if (init_i && !aes_busy) begin
        key_q <= key_i;
        counter_q <= counter_i;
      end
      if (aes_start) counter_q <= counter_q + 1'b1;
      if (aes_done) begin
        stream_o <= aes_block;
        stream_valid_o <= 1'b1;
      end
    end
  end
endmodule
