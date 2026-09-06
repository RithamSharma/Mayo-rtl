`timescale 1ns/1ps

// MAYO Round-1 AES-128-CTR PRF. Counter block = 96 zero bits followed by a
// big-endian 32-bit block counter, beginning at zero. Output is a byte stream.
module aes128_ctr_stream (
  input  logic         clk_i,
  input  logic         rst_ni,
  input  logic         start_i,
  input  logic [127:0] key_i,
  input  logic [31:0]  output_bytes_i,
  output logic         out_valid_o,
  input  logic         out_ready_i,
  output logic [7:0]   out_byte_o,
  output logic         busy_o,
  output logic         done_o
);
  typedef enum logic [2:0] {S_IDLE, S_LAUNCH, S_WAIT, S_STREAM} state_e;
  state_e control_q;
  logic [127:0] key_q;
  logic [31:0] counter_q;
  logic [31:0] output_count_q;
  logic [31:0] output_bytes_q;
  logic [3:0] byte_pos_q;
  logic [127:0] encrypted_block_q;
  logic aes_start;
  logic aes_busy;
  logic aes_done;
  logic [127:0] aes_result;

  assign aes_start = (control_q == S_LAUNCH) && !aes_busy;
  assign out_valid_o = (control_q == S_STREAM) &&
                       (output_count_q < output_bytes_q);
  assign out_byte_o = encrypted_block_q[127-8*byte_pos_q -: 8];

  aes128_encrypt u_aes (
    .clk_i, .rst_ni, .start_i(aes_start), .key_i(key_q),
    .block_i({96'd0,counter_q}), .block_o(aes_result),
    .busy_o(aes_busy), .done_o(aes_done)
  );

  always_ff @(posedge clk_i or negedge rst_ni) begin
    if (!rst_ni) begin
      control_q         <= S_IDLE;
      key_q             <= '0;
      counter_q         <= '0;
      output_count_q    <= '0;
      output_bytes_q    <= '0;
      byte_pos_q        <= '0;
      encrypted_block_q <= '0;
      busy_o            <= 1'b0;
      done_o            <= 1'b0;
    end else begin
      done_o <= 1'b0;
      case (control_q)
        S_IDLE: if (start_i) begin
          key_q          <= key_i;
          counter_q      <= '0;
          output_count_q <= '0;
          output_bytes_q <= output_bytes_i;
          byte_pos_q     <= '0;
          if (output_bytes_i == 0) begin
            done_o <= 1'b1;
          end else begin
            busy_o    <= 1'b1;
            control_q <= S_LAUNCH;
          end
        end
        S_LAUNCH: if (!aes_busy) control_q <= S_WAIT;
        S_WAIT: if (aes_done) begin
          encrypted_block_q <= aes_result;
          byte_pos_q        <= '0;
          control_q         <= S_STREAM;
        end
        S_STREAM: if (out_valid_o && out_ready_i) begin
          output_count_q <= output_count_q + 1'b1;
          if (output_count_q + 1'b1 == output_bytes_q) begin
            control_q <= S_IDLE;
            busy_o    <= 1'b0;
            done_o    <= 1'b1;
          end else if (byte_pos_q == 4'd15) begin
            counter_q <= counter_q + 1'b1;
            control_q <= S_LAUNCH;
          end else begin
            byte_pos_q <= byte_pos_q + 1'b1;
          end
        end
        default: begin
          control_q <= S_IDLE;
          busy_o    <= 1'b0;
          done_o    <= 1'b1;
        end
      endcase
    end
  end
endmodule
