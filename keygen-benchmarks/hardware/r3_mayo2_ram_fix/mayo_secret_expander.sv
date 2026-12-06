`timescale 1ns/1ps

module mayo_secret_expander (
    input  logic clk,
    input  logic rst_n,
    input  logic start,
    input  logic [mayo_params_pkg::MAYO_CSK_BYTES*8-1:0] compact_secret_key,

    output logic [mayo_params_pkg::MAYO_PK_SEED_BYTES*8-1:0] seed_pk,
    output logic oil_valid,
    input  logic oil_ready,
    output logic [$clog2(mayo_params_pkg::MAYO_V*mayo_params_pkg::MAYO_O)-1:0] oil_index,
    output mayo_params_pkg::gf16_t oil_data,

    output logic busy,
    output logic done
);
    import mayo_params_pkg::*;

    localparam int unsigned EXPANSION_BYTES = MAYO_PK_SEED_BYTES + MAYO_O_BYTES;

    typedef enum logic [2:0] {
        IDLE,
        START_HASH,
        FEED_SECRET,
        FINISH_HASH,
        CAPTURE_HASH,
        EMIT_OIL,
        FINISH
    } state_t;

    state_t state;
    logic [MAYO_CSK_BYTES*8-1:0] secret_key_latched;
    (* ram_style = "distributed" *) logic [7:0] oil_bytes [0:MAYO_O_BYTES-1];
    logic [$clog2(MAYO_CSK_BYTES)-1:0] secret_index;
    logic [$clog2(EXPANSION_BYTES)-1:0] expansion_index;

    logic shake_start;
    logic shake_input_valid;
    logic shake_input_ready;
    logic [7:0] shake_input_data;
    logic shake_finish;
    logic shake_output_valid;
    logic shake_output_ready;
    logic [7:0] shake_output_data;
    logic shake_done;

    assign busy = state != IDLE && state != FINISH;
    assign shake_start = state == START_HASH;
    assign shake_input_valid = state == FEED_SECRET;
    assign shake_input_data = secret_key_latched[
        MAYO_CSK_BYTES*8-1-secret_index*8 -: 8
    ];
    assign shake_finish = state == FINISH_HASH;
    assign shake_output_ready = state == CAPTURE_HASH;
    assign oil_valid = state == EMIT_OIL;
    assign oil_data = oil_index[0]
        ? oil_bytes[oil_index[9:1]][7:4]
        : oil_bytes[oil_index[9:1]][3:0];

    // No asynchronous reset on the RAM. SHAKE overwrites every byte before
    // EMIT_OIL starts. One clocked write port permits distributed RAM inference.
    always_ff @(posedge clk)
        if (rst_n && state == CAPTURE_HASH && shake_output_valid
            && expansion_index >= MAYO_PK_SEED_BYTES
            && expansion_index < EXPANSION_BYTES)
            oil_bytes[expansion_index-MAYO_PK_SEED_BYTES] <= shake_output_data;

    shake256 hash (
        .clk(clk),
        .rst_n(rst_n),
        .start(shake_start),
        .output_length(EXPANSION_BYTES),
        .input_valid(shake_input_valid),
        .input_ready(shake_input_ready),
        .input_data(shake_input_data),
        .finish(shake_finish),
        .output_valid(shake_output_valid),
        .output_ready(shake_output_ready),
        .output_data(shake_output_data),
        .done(shake_done)
    );

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            state <= IDLE;
            secret_key_latched <= '0;
            seed_pk <= '0;
            secret_index <= '0;
            expansion_index <= '0;
            oil_index <= '0;
            done <= 1'b0;
        end else begin
            done <= 1'b0;
            case (state)
                IDLE: begin
                    if (start) begin
                        secret_key_latched <= compact_secret_key;
                        seed_pk <= '0;
                        secret_index <= '0;
                        state <= START_HASH;
                    end
                end

                START_HASH: state <= FEED_SECRET;

                FEED_SECRET: begin
                    if (shake_input_ready) begin
                        if (secret_index == MAYO_CSK_BYTES - 1) begin
                            expansion_index <= '0;
                            state <= FINISH_HASH;
                        end else begin
                            secret_index <= secret_index + 1'b1;
                        end
                    end
                end

                FINISH_HASH: state <= CAPTURE_HASH;

                CAPTURE_HASH: begin
                    if (shake_output_valid) begin
                        if (expansion_index < MAYO_PK_SEED_BYTES) begin
                            seed_pk[127-expansion_index*8 -: 8] <= shake_output_data;
                        end
                        expansion_index <= expansion_index + 1'b1;
                    end
                    if (shake_done) begin
                        oil_index <= '0;
                        state <= EMIT_OIL;
                    end
                end

                EMIT_OIL: begin
                    if (oil_ready) begin
                        if (oil_index == MAYO_V*MAYO_O - 1) begin
                            state <= FINISH;
                        end else begin
                            oil_index <= oil_index + 1'b1;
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
