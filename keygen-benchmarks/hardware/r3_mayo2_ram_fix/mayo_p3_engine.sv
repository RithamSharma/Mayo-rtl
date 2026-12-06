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

    typedef enum logic [4:0] {
        IDLE,
        CLEAR,
        START_COEFFICIENTS,
        READ_P1,
        READ_P1_ACC,
        ACCUMULATE_P1,
        READ_P2,
        READ_P2_ACC,
        ACCUMULATE_P2,
        READ_FULL,
        COMPUTE_FULL,
        OUTPUT_READ_A,
        OUTPUT_READ_B,
        OUTPUT_CAPTURE,
        EMIT_P3,
        FINISH
    } state_t;

    state_t state;
    // These arrays have no asynchronous reset. Each memory is written through
    // one synchronous port; linear/full reads are registered. The CLEAR state
    // explicitly initializes every accumulator before any read can occur.
    (* ram_style = "distributed" *) gf16_t oil [0:LINEAR_VECTORS-1];
    (* ram_style = "block" *) mvec_t p1o_plus_p2 [0:LINEAR_VECTORS-1];
    (* ram_style = "block" *) mvec_t full [0:FULL_VECTORS-1];
    localparam int LA = $clog2(LINEAR_VECTORS);
    localparam int FA = $clog2(FULL_VECTORS);
    logic linear_we, linear_re, full_we, full_re;
    logic [LA-1:0] linear_addr, oil_addr;
    logic [FA-1:0] full_addr;
    mvec_t linear_wdata, linear_q, full_wdata, full_q;
    mvec_t first_output, p2_coefficient;
    gf16_t oil_q;
    // Synchronous single-port RAM templates: read OR write per memory per
    // edge. No reset on either the array or the RAM read register; no reliance
    // on device-specific read-during-write behavior.
    always_ff @(posedge clk) begin
        if (linear_we) p1o_plus_p2[linear_addr] <= linear_wdata;
        else if (linear_re) linear_q <= p1o_plus_p2[linear_addr];
    end
    always_ff @(posedge clk) begin
        if (full_we) full[full_addr] <= full_wdata;
        else if (full_re) full_q <= full[full_addr];
    end
    // Oil uses a small distributed RAM with exactly one write port.
    always_ff @(posedge clk)
        if (rst_n && state == IDLE && oil_write_valid)
            oil[oil_write_index] <= oil_write_data;
    assign oil_q = oil[oil_addr];
    // One address multiplexor and one write-data multiplexor per RAM.
    // Every address is in range in the states that enable its port.
    always_comb begin
        linear_we = 0; linear_re = 0; linear_addr = '0; linear_wdata = '0;
        full_we = 0; full_re = 0; full_addr = '0; full_wdata = '0;
        oil_addr = '0;
        if (rst_n) begin
            case (state)
                CLEAR: begin
                    linear_we = 1; linear_addr = clear_index;
                    if (clear_index < FULL_VECTORS) begin
                        full_we = 1; full_addr = FA'(clear_index);
                    end
                end
                READ_P1_ACC, ACCUMULATE_P1: begin
                    linear_addr = LA'(int'(p1_row)*MAYO_O + int'(oil_col));
                    oil_addr = LA'(int'(p1_col)*MAYO_O + int'(oil_col));
                    if (state == READ_P1_ACC) linear_re = 1;
                    else begin
                        linear_we = 1;
                        linear_wdata = linear_q ^ mvec_mul(p1_coefficient, oil_q);
                    end
                end
                READ_P2_ACC, ACCUMULATE_P2: begin
                    linear_addr = LA'(int'(p2_row)*MAYO_O + int'(p2_col));
                    if (state == READ_P2_ACC) linear_re = 1;
                    else begin
                        linear_we = 1;
                        linear_wdata = linear_q ^ p2_coefficient;
                    end
                end
                READ_FULL, COMPUTE_FULL: begin
                    linear_addr = LA'(int'(source_row)*MAYO_O + int'(full_col));
                    full_addr = FA'(int'(full_row)*MAYO_O + int'(full_col));
                    oil_addr = LA'(int'(source_row)*MAYO_O + int'(full_row));
                    if (state == READ_FULL) begin
                        linear_re = 1; full_re = 1;
                    end else begin
                        full_we = 1;
                        full_wdata = full_q ^ mvec_mul(linear_q, oil_q);
                    end
                end
                OUTPUT_READ_A: begin
                    full_re = 1;
                    full_addr = FA'(int'(output_row)*MAYO_O + int'(output_col));
                end
                OUTPUT_READ_B: begin
                    full_re = 1;
                    full_addr = FA'(int'(output_col)*MAYO_O + int'(output_row));
                end
                default: begin end
            endcase
        end
    end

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
    // p3_data is latched before EMIT_P3 and holds during output backpressure.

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
            p2_coefficient <= '0;
            first_output <= '0;
            p3_data <= '0;
            done <= 1'b0;
        end else begin
            done <= 1'b0;

            case (state)
                IDLE: begin
                    if (start) begin
                        clear_index <= '0;
                        state <= CLEAR;
                    end
                end

                CLEAR: begin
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
                        state <= READ_P1_ACC;
                    end
                end

                // Registered accumulator read, then XOR-product writeback.
                READ_P1_ACC: state <= ACCUMULATE_P1;
                ACCUMULATE_P1: begin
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
                        state <= READ_P1_ACC;
                    end
                end

                READ_P2: begin
                    if (coefficient_valid) begin
                        p2_coefficient <= coefficient;
                        state <= READ_P2_ACC;
                    end
                end
                READ_P2_ACC: state <= ACCUMULATE_P2;
                ACCUMULATE_P2: begin
                        state <= READ_P2;
                        if (p2_row == MAYO_V - 1 && p2_col == MAYO_O - 1) begin
                            source_row <= '0;
                            full_row <= '0;
                            full_col <= '0;
                            state <= READ_FULL;
                        end else if (p2_col == MAYO_O - 1) begin
                            p2_row <= p2_row + 1'b1;
                            p2_col <= '0;
                        end else begin
                            p2_col <= p2_col + 1'b1;
                        end
                end

                READ_FULL: state <= COMPUTE_FULL;
                COMPUTE_FULL: begin
                    state <= READ_FULL;
                    if (full_col == MAYO_O - 1) begin
                        full_col <= '0;
                        if (full_row == MAYO_O - 1) begin
                            full_row <= '0;
                            if (source_row == MAYO_V - 1) begin
                                output_row <= '0;
                                output_col <= '0;
                                p3_index <= '0;
                                state <= OUTPUT_READ_A;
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

                // Upper(C) is C_ij ^ C_ji for i != j; diagonal is C_ii.
                // Two registered reads avoid asynchronous multiport memories.
                OUTPUT_READ_A: state <= OUTPUT_READ_B;
                OUTPUT_READ_B: begin
                    first_output <= full_q;
                    state <= OUTPUT_CAPTURE;
                end
                OUTPUT_CAPTURE: begin
                    p3_data <= first_output ^ ((output_row == output_col) ? '0 : full_q);
                    state <= EMIT_P3;
                end
                EMIT_P3: begin
                    if (p3_ready) begin
                        if (output_row == MAYO_O - 1 && output_col == MAYO_O - 1) begin
                            state <= FINISH;
                        end else begin
                            p3_index <= p3_index + 1'b1;
                            state <= OUTPUT_READ_A;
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
