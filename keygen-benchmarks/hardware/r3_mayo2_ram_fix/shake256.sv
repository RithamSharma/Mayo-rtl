`timescale 1ns/1ps

module shake256 (
    input  logic clk,
    input  logic rst_n,
    input  logic start,
    input  logic [31:0] output_length,

    input  logic input_valid,
    output logic input_ready,
    input  logic [7:0] input_data,
    input  logic finish,

    output logic output_valid,
    input  logic output_ready,
    output logic [7:0] output_data,
    output logic done
);
    localparam int unsigned RATE_BYTES = 136;
    localparam int unsigned RATE_INDEX_W = $clog2(RATE_BYTES);

    typedef enum logic [2:0] {
        IDLE,
        ABSORB,
        PERMUTE_ABSORB,
        PERMUTE_FINAL,
        SQUEEZE,
        PERMUTE_SQUEEZE
    } state_t;

    state_t state;
    logic [63:0] lanes [0:24];
    logic [1599:0] packed_state;
    logic [1599:0] round_result;
    logic [4:0] round_index;
    logic [RATE_INDEX_W-1:0] rate_index;
    logic [31:0] requested_length;
    logic [31:0] bytes_output;

    localparam int unsigned RHO [0:24] = '{
        0, 1, 62, 28, 27,
        36, 44, 6, 55, 20,
        3, 10, 43, 25, 39,
        41, 45, 15, 21, 8,
        18, 2, 61, 56, 14
    };

    function automatic logic [63:0] rotate_left(
        input logic [63:0] value,
        input int unsigned amount
    );
        if (amount == 0) begin
            return value;
        end
        return (value << amount) | (value >> (64 - amount));
    endfunction

    function automatic logic [63:0] round_constant(input logic [4:0] round);
        case (round)
            0:  return 64'h0000000000000001;
            1:  return 64'h0000000000008082;
            2:  return 64'h800000000000808a;
            3:  return 64'h8000000080008000;
            4:  return 64'h000000000000808b;
            5:  return 64'h0000000080000001;
            6:  return 64'h8000000080008081;
            7:  return 64'h8000000000008009;
            8:  return 64'h000000000000008a;
            9:  return 64'h0000000000000088;
            10: return 64'h0000000080008009;
            11: return 64'h000000008000000a;
            12: return 64'h000000008000808b;
            13: return 64'h800000000000008b;
            14: return 64'h8000000000008089;
            15: return 64'h8000000000008003;
            16: return 64'h8000000000008002;
            17: return 64'h8000000000000080;
            18: return 64'h000000000000800a;
            19: return 64'h800000008000000a;
            20: return 64'h8000000080008081;
            21: return 64'h8000000000008080;
            22: return 64'h0000000080000001;
            default: return 64'h8000000080008008;
        endcase
    endfunction

    function automatic logic [1599:0] keccak_round(
        input logic [1599:0] input_state,
        input logic [4:0] round
    );
        logic [63:0] a [0:24];
        logic [63:0] b [0:24];
        logic [63:0] c [0:4];
        logic [63:0] d [0:4];
        logic [1599:0] output_state;
        logic [4:0] destination;
        begin
            for (int unsigned index = 0; index < 25; index++) begin
                a[index] = input_state[index*64 +: 64];
            end

            for (int unsigned x = 0; x < 5; x++) begin
                c[x] = a[x] ^ a[x + 5] ^ a[x + 10] ^ a[x + 15] ^ a[x + 20];
            end
            for (int unsigned x = 0; x < 5; x++) begin
                d[x] = c[(x + 4) % 5] ^ rotate_left(c[(x + 1) % 5], 1);
            end
            for (int unsigned y = 0; y < 5; y++) begin
                for (int unsigned x = 0; x < 5; x++) begin
                    a[x + 5*y] ^= d[x];
                end
            end

            for (int unsigned y = 0; y < 5; y++) begin
                for (int unsigned x = 0; x < 5; x++) begin
                    destination = y + 5 * ((2*x + 3*y) % 5);
                    b[destination] = rotate_left(a[x + 5*y], RHO[x + 5*y]);
                end
            end

            for (int unsigned y = 0; y < 5; y++) begin
                for (int unsigned x = 0; x < 5; x++) begin
                    a[x + 5*y] = b[x + 5*y]
                        ^ ((~b[(x + 1) % 5 + 5*y]) & b[(x + 2) % 5 + 5*y]);
                end
            end
            a[0] ^= round_constant(round);

            output_state = '0;
            for (int unsigned index = 0; index < 25; index++) begin
                output_state[index*64 +: 64] = a[index];
            end
            return output_state;
        end
    endfunction

    always_comb begin
        packed_state = '0;
        for (int unsigned index = 0; index < 25; index++) begin
            packed_state[index*64 +: 64] = lanes[index];
        end
        round_result = keccak_round(packed_state, round_index);
    end

    assign input_ready = state == ABSORB && !finish;
    assign output_valid = state == SQUEEZE && bytes_output < requested_length;
    assign output_data = packed_state[rate_index*8 +: 8];

    always_ff @(posedge clk or negedge rst_n) begin : sponge_fsm
        logic [4:0] lane_index;
        logic [5:0] byte_offset;

        if (!rst_n) begin
            state <= IDLE;
            round_index <= '0;
            rate_index <= '0;
            requested_length <= '0;
            bytes_output <= '0;
            done <= 1'b0;
            for (int unsigned index = 0; index < 25; index++) begin
                lanes[index] <= '0;
            end
        end else begin
            done <= 1'b0;
            case (state)
                IDLE: begin
                    if (start) begin
                        for (int unsigned index = 0; index < 25; index++) begin
                            lanes[index] <= '0;
                        end
                        requested_length <= output_length;
                        bytes_output <= '0;
                        rate_index <= '0;
                        state <= ABSORB;
                    end
                end

                ABSORB: begin
                    lane_index = rate_index[7:3];
                    byte_offset = {rate_index[2:0], 3'b000};
                    if (finish) begin
                        lanes[lane_index][byte_offset +: 8] <=
                            lanes[lane_index][byte_offset +: 8] ^ 8'h1f;
                        lanes[(RATE_BYTES - 1) / 8][56 +: 8] <=
                            lanes[(RATE_BYTES - 1) / 8][56 +: 8] ^ 8'h80;
                        if (rate_index == RATE_BYTES - 1) begin
                            lanes[lane_index][byte_offset +: 8] <=
                                lanes[lane_index][byte_offset +: 8] ^ 8'h9f;
                        end
                        round_index <= '0;
                        state <= PERMUTE_FINAL;
                    end else if (input_valid) begin
                        lanes[lane_index][byte_offset +: 8] <=
                            lanes[lane_index][byte_offset +: 8] ^ input_data;
                        if (rate_index == RATE_BYTES - 1) begin
                            rate_index <= '0;
                            round_index <= '0;
                            state <= PERMUTE_ABSORB;
                        end else begin
                            rate_index <= rate_index + 1'b1;
                        end
                    end
                end

                PERMUTE_ABSORB,
                PERMUTE_FINAL,
                PERMUTE_SQUEEZE: begin
                    for (int unsigned index = 0; index < 25; index++) begin
                        lanes[index] <= round_result[index*64 +: 64];
                    end
                    if (round_index == 23) begin
                        round_index <= '0;
                        rate_index <= '0;
                        if (state == PERMUTE_ABSORB) begin
                            state <= ABSORB;
                        end else begin
                            state <= SQUEEZE;
                        end
                    end else begin
                        round_index <= round_index + 1'b1;
                    end
                end

                SQUEEZE: begin
                    if (requested_length == 0) begin
                        done <= 1'b1;
                        state <= IDLE;
                    end else if (output_valid && output_ready) begin
                        if (bytes_output + 1 == requested_length) begin
                            bytes_output <= bytes_output + 1'b1;
                            done <= 1'b1;
                            state <= IDLE;
                        end else begin
                            bytes_output <= bytes_output + 1'b1;
                            if (rate_index == RATE_BYTES - 1) begin
                                round_index <= '0;
                                rate_index <= '0;
                                state <= PERMUTE_SQUEEZE;
                            end else begin
                                rate_index <= rate_index + 1'b1;
                            end
                        end
                    end
                end

                default: state <= IDLE;
            endcase
        end
    end
endmodule
