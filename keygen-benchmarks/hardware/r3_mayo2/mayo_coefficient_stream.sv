`timescale 1ns/1ps

module mayo_coefficient_stream (
    input  logic clk,
    input  logic rst_n,
    input  logic start,
    input  logic [127:0] seed_pk,
    output logic coefficient_valid,
    input  logic coefficient_ready,
    output mayo_params_pkg::mvec_t coefficient,
    output logic done
);
    import mayo_params_pkg::*;

    localparam int unsigned COEFFICIENT_VECTORS =
        (MAYO_P1_BYTES + MAYO_P2_BYTES) / MAYO_M_BYTES;

    aes128_mvec_stream stream (
        .clk(clk),
        .rst_n(rst_n),
        .start(start),
        .key(seed_pk),
        .iv('0),
        .vector_count(COEFFICIENT_VECTORS),
        .output_valid(coefficient_valid),
        .output_ready(coefficient_ready),
        .output_vector(coefficient),
        .done(done)
    );
endmodule
