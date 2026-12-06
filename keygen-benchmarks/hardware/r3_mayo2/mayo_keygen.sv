`timescale 1ns/1ps

module mayo_keygen (
    input  logic clk,
    input  logic rst_n,
    input  logic start,
    input  logic [mayo_params_pkg::MAYO_CSK_BYTES*8-1:0] entropy_seed,

    output logic secret_key_valid,
    input  logic secret_key_ready,
    output logic [$clog2(mayo_params_pkg::MAYO_CSK_BYTES)-1:0] secret_key_index,
    output logic [7:0] secret_key_data,

    output logic public_key_valid,
    input  logic public_key_ready,
    output logic [$clog2(mayo_params_pkg::MAYO_CPK_BYTES)-1:0] public_key_index,
    output logic [7:0] public_key_data,

    output logic busy,
    output logic done
);
    import mayo_params_pkg::*;

    typedef enum logic [3:0] {
        IDLE,
        START_EXPANSION,
        LOAD_OIL,
        START_P3,
        EMIT_SECRET_KEY,
        EMIT_PUBLIC_SEED,
        EMIT_P3,
        WAIT_P3,
        FINISH
    } state_t;

    state_t state;
    logic [MAYO_CSK_BYTES*8-1:0] entropy_latched;
    logic [MAYO_PK_SEED_BYTES*8-1:0] seed_pk;
    logic expansion_start;
    logic expansion_oil_valid;
    logic [$clog2(MAYO_V*MAYO_O)-1:0] expansion_oil_index;
    gf16_t expansion_oil_data;
    logic expansion_done;

    logic p3_start;
    logic p3_valid;
    logic p3_ready;
    logic [$clog2(MAYO_P3_VECTORS)-1:0] p3_vector_index;
    mvec_t p3_data;
    logic p3_done;
    logic [$clog2(MAYO_M_BYTES)-1:0] p3_byte_index;
    logic [$clog2(MAYO_PK_SEED_BYTES)-1:0] seed_byte_index;

    assign busy = state != IDLE && state != FINISH;
    assign expansion_start = state == START_EXPANSION;
    assign p3_start = state == START_P3;
    assign secret_key_valid = state == EMIT_SECRET_KEY;
    assign public_key_valid = state == EMIT_PUBLIC_SEED
        || (state == EMIT_P3 && p3_valid);
    assign secret_key_data = entropy_latched[
        MAYO_CSK_BYTES*8-1-secret_key_index*8 -: 8
    ];
    assign public_key_data = state == EMIT_PUBLIC_SEED
        ? seed_pk[127-seed_byte_index*8 -: 8]
        : p3_data[p3_byte_index*8 +: 8];
    assign p3_ready = state == EMIT_P3
        && public_key_ready
        && p3_byte_index == MAYO_M_BYTES - 1;

    mayo_secret_expander secret_expander (
        .clk(clk),
        .rst_n(rst_n),
        .start(expansion_start),
        .compact_secret_key(entropy_latched),
        .seed_pk(seed_pk),
        .oil_valid(expansion_oil_valid),
        .oil_ready(1'b1),
        .oil_index(expansion_oil_index),
        .oil_data(expansion_oil_data),
        .busy(),
        .done(expansion_done)
    );

    mayo_p3_engine p3_engine (
        .clk(clk),
        .rst_n(rst_n),
        .oil_write_valid(state == LOAD_OIL && expansion_oil_valid),
        .oil_write_index(expansion_oil_index),
        .oil_write_data(expansion_oil_data),
        .start(p3_start),
        .seed_pk(seed_pk),
        .p3_valid(p3_valid),
        .p3_ready(p3_ready),
        .p3_index(p3_vector_index),
        .p3_data(p3_data),
        .busy(),
        .done(p3_done)
    );

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            state <= IDLE;
            entropy_latched <= '0;
            secret_key_index <= '0;
            public_key_index <= '0;
            seed_byte_index <= '0;
            p3_byte_index <= '0;
            done <= 1'b0;
        end else begin
            done <= 1'b0;
            case (state)
                IDLE: begin
                    if (start) begin
                        entropy_latched <= entropy_seed;
                        state <= START_EXPANSION;
                    end
                end

                START_EXPANSION: state <= LOAD_OIL;

                LOAD_OIL: begin
                    if (expansion_done) begin
                        state <= START_P3;
                    end
                end

                START_P3: begin
                    secret_key_index <= '0;
                    state <= EMIT_SECRET_KEY;
                end

                EMIT_SECRET_KEY: begin
                    if (secret_key_ready) begin
                        if (secret_key_index == MAYO_CSK_BYTES - 1) begin
                            public_key_index <= '0;
                            seed_byte_index <= '0;
                            state <= EMIT_PUBLIC_SEED;
                        end else begin
                            secret_key_index <= secret_key_index + 1'b1;
                        end
                    end
                end

                EMIT_PUBLIC_SEED: begin
                    if (public_key_ready) begin
                        public_key_index <= public_key_index + 1'b1;
                        if (seed_byte_index == MAYO_PK_SEED_BYTES - 1) begin
                            p3_byte_index <= '0;
                            state <= EMIT_P3;
                        end else begin
                            seed_byte_index <= seed_byte_index + 1'b1;
                        end
                    end
                end

                EMIT_P3: begin
                    if (p3_valid && public_key_ready) begin
                        public_key_index <= public_key_index + 1'b1;
                        if (p3_byte_index == MAYO_M_BYTES - 1) begin
                            p3_byte_index <= '0;
                            if (p3_vector_index == MAYO_P3_VECTORS - 1) begin
                                state <= WAIT_P3;
                            end
                        end else begin
                            p3_byte_index <= p3_byte_index + 1'b1;
                        end
                    end
                end

                WAIT_P3: begin
                    if (p3_done) begin
                        state <= FINISH;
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
