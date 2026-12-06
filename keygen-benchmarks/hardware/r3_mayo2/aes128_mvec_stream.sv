`timescale 1ns/1ps

module aes128_mvec_stream (
    input  logic clk,
    input  logic rst_n,
    input  logic start,
    input  logic [127:0] key,
    input  logic [127:0] iv,
    input  logic [31:0] vector_count,

    output logic output_valid,
    input  logic output_ready,
    output mayo_params_pkg::mvec_t output_vector,
    output logic done
);
    import mayo_params_pkg::*;

    typedef enum logic [1:0] {
        IDLE,
        FIRST_BLOCK,
        SECOND_BLOCK,
        HOLD_OUTPUT
    } state_t;

    state_t state;
    logic [31:0] block_counter;
    logic [31:0] vectors_generated;
    logic [127:0] aes_input;
    logic [127:0] aes_output;
    logic [127:0] first_block;

    function automatic logic [127:0] reverse_bytes(input logic [127:0] value);
        logic [127:0] reversed;
        begin
            for (int unsigned index = 0; index < 16; index++) begin
                reversed[index*8 +: 8] = value[127 - index*8 -: 8];
            end
            return reversed;
        end
    endfunction

    assign aes_input = iv ^ {96'b0, block_counter};
    assign output_valid = state == HOLD_OUTPUT;

    aes128_encrypt encrypt_block (
        .key(key),
        .plaintext(aes_input),
        .ciphertext(aes_output)
    );

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            state <= IDLE;
            block_counter <= '0;
            vectors_generated <= '0;
            first_block <= '0;
            output_vector <= '0;
            done <= 1'b0;
        end else begin
            done <= 1'b0;
            case (state)
                IDLE: begin
                    if (start) begin
                        block_counter <= '0;
                        vectors_generated <= '0;
                        if (vector_count == 0) begin
                            done <= 1'b1;
                        end else begin
                            state <= FIRST_BLOCK;
                        end
                    end
                end

                FIRST_BLOCK: begin
                    first_block <= reverse_bytes(aes_output);
                    block_counter <= block_counter + 1'b1;
                    state <= SECOND_BLOCK;
                end

                SECOND_BLOCK: begin
                    output_vector <= {reverse_bytes(aes_output), first_block};
                    block_counter <= block_counter + 1'b1;
                    state <= HOLD_OUTPUT;
                end

                HOLD_OUTPUT: begin
                    if (output_ready) begin
                        if (vectors_generated + 1 == vector_count) begin
                            done <= 1'b1;
                            state <= IDLE;
                        end else begin
                            vectors_generated <= vectors_generated + 1'b1;
                            state <= FIRST_BLOCK;
                        end
                    end
                end

                default: state <= IDLE;
            endcase
        end
    end
endmodule
