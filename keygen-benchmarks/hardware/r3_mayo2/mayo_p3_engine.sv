`timescale 1ns/1ps

module mayo_p3_engine (
    input  logic clk,
    input  logic rst_n,

    input  logic oil_write_valid,
    input  logic [$clog2(mayo_params_pkg::MAYO_V*mayo_params_pkg::MAYO_O)-1:0]
        oil_write_index,
    input  mayo_params_pkg::gf16_t oil_write_data,

    input  logic start,
    input  logic [127:0] seed_pk,

    output logic p3_valid,
    input  logic p3_ready,
    output logic [$clog2(mayo_params_pkg::MAYO_P3_VECTORS)-1:0] p3_index,
    output mayo_params_pkg::mvec_t p3_data,

    output logic busy,
    output logic done
);
    import mayo_params_pkg::*;

    localparam int unsigned LINEAR_VECTORS = MAYO_V * MAYO_O;
    localparam int unsigned FULL_VECTORS = MAYO_O * MAYO_O;

    typedef enum logic [3:0] {
        IDLE,
        CLEAR,
        START_COEFFICIENTS,
        READ_P1,
        ACCUMULATE_P1,
        READ_P2,
        COMPUTE_FULL,
        EMIT_P3,
        FINISH
    } state_t;

    state_t state;
    gf16_t oil [0:LINEAR_VECTORS-1];
    mvec_t p1o_plus_p2 [0:LINEAR_VECTORS-1];
    mvec_t full [0:FULL_VECTORS-1];

    logic [$clog2(LINEAR_VECTORS)-1:0] clear_index;
    logic [$clog2(MAYO_V)-1:0] p1_row;
    logic [$clog2(MAYO_V)-1:0] p1_col;
    logic [$clog2(MAYO_O)-1:0] oil_col;
    logic [$clog2(MAYO_V)-1:0] p2_row;
    logic [$clog2(MAYO_O)-1:0] p2_col;
    logic [$clog2(MAYO_V)-1:0] source_row;
    logic [$clog2(MAYO_O)-1:0] full_row;
    logic [$clog2(MAYO_O)-1:0] full_col;
    logic [$clog2(MAYO_O)-1:0] output_row;
    logic [$clog2(MAYO_O)-1:0] output_col;
    mvec_t p1_coefficient;

    logic coefficient_start;
    logic coefficient_valid;
    logic coefficient_ready;
    mvec_t coefficient;

    assign busy = state != IDLE && state != FINISH;
    assign coefficient_start = state == START_COEFFICIENTS;
    assign coefficient_ready = state == READ_P1 || state == READ_P2;
    assign p3_valid = state == EMIT_P3;
    assign p3_data = full[output_row*MAYO_O + output_col]
        ^ ((output_row == output_col) ? '0 : full[output_col*MAYO_O + output_row]);

    mayo_coefficient_stream coefficient_expander (
        .clk(clk),
        .rst_n(rst_n),
        .start(coefficient_start),
        .seed_pk(seed_pk),
        .coefficient_valid(coefficient_valid),
        .coefficient_ready(coefficient_ready),
        .coefficient(coefficient),
        .done()
    );

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            state <= IDLE;
            clear_index <= '0;
            p1_row <= '0;
            p1_col <= '0;
            oil_col <= '0;
            p2_row <= '0;
            p2_col <= '0;
            source_row <= '0;
            full_row <= '0;
            full_col <= '0;
            output_row <= '0;
            output_col <= '0;
            p3_index <= '0;
            p1_coefficient <= '0;
            done <= 1'b0;
        end else begin
            done <= 1'b0;
            if (state == IDLE && oil_write_valid) begin
                oil[oil_write_index] <= oil_write_data;
            end

            case (state)
                IDLE: begin
                    if (start) begin
                        clear_index <= '0;
                        state <= CLEAR;
                    end
                end

                CLEAR: begin
                    p1o_plus_p2[clear_index] <= '0;
                    if (clear_index < FULL_VECTORS) begin
                        full[clear_index[$clog2(FULL_VECTORS)-1:0]] <= '0;
                    end
                    if (clear_index == LINEAR_VECTORS - 1) begin
                        p1_row <= '0;
                        p1_col <= '0;
                        state <= START_COEFFICIENTS;
                    end else begin
                        clear_index <= clear_index + 1'b1;
                    end
                end

                START_COEFFICIENTS: state <= READ_P1;

                READ_P1: begin
                    if (coefficient_valid) begin
                        p1_coefficient <= coefficient;
                        oil_col <= '0;
                        state <= ACCUMULATE_P1;
                    end
                end

                ACCUMULATE_P1: begin
                    p1o_plus_p2[p1_row*MAYO_O + oil_col] <=
                        p1o_plus_p2[p1_row*MAYO_O + oil_col]
                        ^ mvec_mul(p1_coefficient, oil[p1_col*MAYO_O + oil_col]);
                    if (oil_col == MAYO_O - 1) begin
                        if (p1_row == MAYO_V - 1 && p1_col == MAYO_V - 1) begin
                            p2_row <= '0;
                            p2_col <= '0;
                            state <= READ_P2;
                        end else begin
                            if (p1_col == MAYO_V - 1) begin
                                p1_row <= p1_row + 1'b1;
                                p1_col <= p1_row + 1'b1;
                            end else begin
                                p1_col <= p1_col + 1'b1;
                            end
                            state <= READ_P1;
                        end
                    end else begin
                        oil_col <= oil_col + 1'b1;
                    end
                end

                READ_P2: begin
                    if (coefficient_valid) begin
                        p1o_plus_p2[p2_row*MAYO_O + p2_col] <=
                            p1o_plus_p2[p2_row*MAYO_O + p2_col] ^ coefficient;
                        if (p2_row == MAYO_V - 1 && p2_col == MAYO_O - 1) begin
                            source_row <= '0;
                            full_row <= '0;
                            full_col <= '0;
                            state <= COMPUTE_FULL;
                        end else if (p2_col == MAYO_O - 1) begin
                            p2_row <= p2_row + 1'b1;
                            p2_col <= '0;
                        end else begin
                            p2_col <= p2_col + 1'b1;
                        end
                    end
                end

                COMPUTE_FULL: begin
                    full[full_row*MAYO_O + full_col] <=
                        full[full_row*MAYO_O + full_col]
                        ^ mvec_mul(
                            p1o_plus_p2[source_row*MAYO_O + full_col],
                            oil[source_row*MAYO_O + full_row]
                        );
                    if (full_col == MAYO_O - 1) begin
                        full_col <= '0;
                        if (full_row == MAYO_O - 1) begin
                            full_row <= '0;
                            if (source_row == MAYO_V - 1) begin
                                output_row <= '0;
                                output_col <= '0;
                                p3_index <= '0;
                                state <= EMIT_P3;
                            end else begin
                                source_row <= source_row + 1'b1;
                            end
                        end else begin
                            full_row <= full_row + 1'b1;
                        end
                    end else begin
                        full_col <= full_col + 1'b1;
                    end
                end

                EMIT_P3: begin
                    if (p3_ready) begin
                        if (output_row == MAYO_O - 1 && output_col == MAYO_O - 1) begin
                            state <= FINISH;
                        end else begin
                            p3_index <= p3_index + 1'b1;
                            if (output_col == MAYO_O - 1) begin
                                output_row <= output_row + 1'b1;
                                output_col <= output_row + 1'b1;
                            end else begin
                                output_col <= output_col + 1'b1;
                            end
                        end
                    end
                end

                FINISH: begin
                    done <= 1'b1;
                    state <= IDLE;
                end

                default: state <= IDLE;
            endcase
        end
    end
endmodule
