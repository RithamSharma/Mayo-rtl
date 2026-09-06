`timescale 1ns/1ps

// Byte-stream SHAKE256 with a 1088-bit rate. start_i supplies the exact input
// and requested output lengths. Input and output obey ready/valid handshakes.
module shake256_stream (
  input  logic        clk_i,
  input  logic        rst_ni,
  input  logic        start_i,
  input  logic [31:0] message_bytes_i,
  input  logic [31:0] output_bytes_i,
  input  logic        in_valid_i,
  output logic        in_ready_o,
  input  logic [7:0]  in_byte_i,
  output logic        out_valid_o,
  input  logic        out_ready_i,
  output logic [7:0]  out_byte_o,
  output logic        busy_o,
  output logic        done_o
);
  localparam int unsigned RATE_BYTES = 136;

  typedef enum logic [2:0] {
    S_IDLE, S_ABSORB, S_PAD, S_PERM_START, S_PERM_WAIT, S_SQUEEZE
  } state_e;

  state_e control_q;
  state_e after_permutation_q;
  logic [1599:0] sponge_q;
  logic [7:0] rate_pos_q;
  logic [31:0] input_count_q;
  logic [31:0] output_count_q;
  logic [31:0] message_bytes_q;
  logic [31:0] output_bytes_q;
  logic permutation_busy;
  logic permutation_done;
  logic [1599:0] permutation_result;
  logic permutation_start;

  assign permutation_start = (control_q == S_PERM_START) && !permutation_busy;
  assign in_ready_o = (control_q == S_ABSORB);
  assign out_valid_o = (control_q == S_SQUEEZE) &&
                       (output_count_q < output_bytes_q);
  assign out_byte_o = sponge_q[8*rate_pos_q +: 8];

  keccak_f1600 u_permutation (
    .clk_i,
    .rst_ni,
    .start_i (permutation_start),
    .state_i (sponge_q),
    .state_o (permutation_result),
    .busy_o  (permutation_busy),
    .done_o  (permutation_done)
  );

  always_ff @(posedge clk_i or negedge rst_ni) begin : p_control
    logic [1599:0] next_sponge;
    if (!rst_ni) begin
      control_q           <= S_IDLE;
      after_permutation_q <= S_IDLE;
      sponge_q            <= '0;
      rate_pos_q          <= '0;
      input_count_q       <= '0;
      output_count_q      <= '0;
      message_bytes_q     <= '0;
      output_bytes_q      <= '0;
      busy_o              <= 1'b0;
      done_o              <= 1'b0;
    end else begin
      done_o <= 1'b0;
      case (control_q)
        S_IDLE: begin
          if (start_i) begin
            sponge_q        <= '0;
            rate_pos_q      <= '0;
            input_count_q   <= '0;
            output_count_q  <= '0;
            message_bytes_q <= message_bytes_i;
            output_bytes_q  <= output_bytes_i;
            busy_o          <= 1'b1;
            if (message_bytes_i == 0) control_q <= S_PAD;
            else control_q <= S_ABSORB;
          end
        end

        S_ABSORB: begin
          if (in_valid_i && in_ready_o) begin
            next_sponge = sponge_q;
            next_sponge[8*rate_pos_q +: 8] =
              next_sponge[8*rate_pos_q +: 8] ^ in_byte_i;
            sponge_q      <= next_sponge;
            input_count_q <= input_count_q + 1'b1;
            if (rate_pos_q == RATE_BYTES-1) begin
              rate_pos_q          <= '0;
              if (input_count_q + 1'b1 == message_bytes_q)
                after_permutation_q <= S_PAD;
              else
                after_permutation_q <= S_ABSORB;
              control_q <= S_PERM_START;
            end else begin
              rate_pos_q <= rate_pos_q + 1'b1;
              if (input_count_q + 1'b1 == message_bytes_q)
                control_q <= S_PAD;
            end
          end
        end

        S_PAD: begin
          next_sponge = sponge_q;
          next_sponge[8*rate_pos_q +: 8] =
            next_sponge[8*rate_pos_q +: 8] ^ 8'h1f;
          next_sponge[8*(RATE_BYTES-1) +: 8] =
            next_sponge[8*(RATE_BYTES-1) +: 8] ^ 8'h80;
          sponge_q            <= next_sponge;
          rate_pos_q          <= '0;
          after_permutation_q <= S_SQUEEZE;
          control_q           <= S_PERM_START;
        end

        S_PERM_START: begin
          if (!permutation_busy) control_q <= S_PERM_WAIT;
        end

        S_PERM_WAIT: begin
          if (permutation_done) begin
            sponge_q <= permutation_result;
            if ((after_permutation_q == S_SQUEEZE) &&
                (output_bytes_q == 0)) begin
              control_q <= S_IDLE;
              busy_o    <= 1'b0;
              done_o    <= 1'b1;
            end else begin
              control_q <= after_permutation_q;
            end
          end
        end

        S_SQUEEZE: begin
          if (out_valid_o && out_ready_i) begin
            output_count_q <= output_count_q + 1'b1;
            if (output_count_q + 1'b1 == output_bytes_q) begin
              control_q <= S_IDLE;
              busy_o    <= 1'b0;
              done_o    <= 1'b1;
            end else if (rate_pos_q == RATE_BYTES-1) begin
              rate_pos_q          <= '0;
              after_permutation_q <= S_SQUEEZE;
              control_q           <= S_PERM_START;
            end else begin
              rate_pos_q <= rate_pos_q + 1'b1;
            end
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
