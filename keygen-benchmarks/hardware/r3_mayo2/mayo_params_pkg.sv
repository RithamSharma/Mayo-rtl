`timescale 1ns/1ps

package mayo_params_pkg;
    localparam int unsigned GF16_BITS = 4;
    localparam int unsigned MAYO_Q = 16;

    // MAYO_2, MAYO-C commit 74de637a7c4a7f9fafa888183bc05f5cf920cd2d.
    localparam int unsigned MAYO_N = 86;
    localparam int unsigned MAYO_M = 64;
    localparam int unsigned MAYO_O = 13;
    localparam int unsigned MAYO_V = MAYO_N - MAYO_O;
    localparam int unsigned MAYO_K = 5;

    localparam int unsigned MAYO_SK_SEED_BYTES = 24;
    localparam int unsigned MAYO_PK_SEED_BYTES = 16;
    localparam int unsigned MAYO_SALT_BYTES = 24;
    localparam int unsigned MAYO_DIGEST_BYTES = 32;
    localparam int unsigned MAYO_LAMBDA_SEED_BYTES = 32;

    localparam int unsigned MAYO_M_BYTES = 32;
    localparam int unsigned MAYO_O_BYTES = 475;
    localparam int unsigned MAYO_V_BYTES = 37;
    localparam int unsigned MAYO_R_BYTES = 33;
    localparam int unsigned MAYO_P1_BYTES = 86432;
    localparam int unsigned MAYO_P2_BYTES = 30368;
    localparam int unsigned MAYO_P3_BYTES = 2912;
    localparam int unsigned MAYO_CSK_BYTES = 24;
    localparam int unsigned MAYO_CPK_BYTES = 2928;
    localparam int unsigned MAYO_SIG_BYTES = 239;

    localparam int unsigned MAYO_A_VARS = MAYO_K * MAYO_O;
    localparam int unsigned MAYO_A_COLS = MAYO_A_VARS + 1;
    localparam int unsigned MAYO_WHIPPING_TERMS = MAYO_K * (MAYO_K + 1) / 2;
    localparam int unsigned MAYO_P1_VECTORS = MAYO_V * (MAYO_V + 1) / 2;
    localparam int unsigned MAYO_P2_VECTORS = MAYO_V * MAYO_O;
    localparam int unsigned MAYO_P3_VECTORS = MAYO_O * (MAYO_O + 1) / 2;

    typedef logic [GF16_BITS-1:0] gf16_t;
    typedef logic [MAYO_M*GF16_BITS-1:0] mvec_t;

    // f(z) = z^64 + x^3*z^3 + x*z^2 + x^3.
    localparam gf16_t MAYO_F_TAIL [0:3] = '{4'h8, 4'h0, 4'h2, 4'h8};

    // Entry l gives the unordered (row, column) pair carrying z^l.
    localparam logic [2:0] MAYO_WHIP_ROW [0:MAYO_WHIPPING_TERMS-1] =
        '{1, 3, 4, 2, 3, 4, 4, 4, 2, 4, 3, 0, 3, 1, 2};
    localparam logic [2:0] MAYO_WHIP_COL [0:MAYO_WHIPPING_TERMS-1] =
        '{1, 2, 1, 0, 0, 2, 0, 4, 2, 3, 1, 0, 3, 0, 1};

    function automatic gf16_t gf16_mul(input gf16_t a, input gf16_t b);
        logic [6:0] product;
        begin
            product = '0;
            for (int unsigned i = 0; i < GF16_BITS; i++) begin
                if (b[i]) begin
                    product ^= ({3'b0, a} << i);
                end
            end
            for (int i = 6; i >= 4; i--) begin
                if (product[i]) begin
                    product ^= (7'h13 << (i - 4));
                end
            end
            return product[3:0];
        end
    endfunction

    function automatic gf16_t gf16_inv(input gf16_t a);
        gf16_t a2;
        gf16_t a4;
        gf16_t a8;
        begin
            a2 = gf16_mul(a, a);
            a4 = gf16_mul(a2, a2);
            a8 = gf16_mul(a4, a4);
            return gf16_mul(gf16_mul(a8, a4), a2);
        end
    endfunction

    function automatic mvec_t mvec_mul(input mvec_t vector, input gf16_t scalar);
        mvec_t result;
        begin
            for (int unsigned index = 0; index < MAYO_M; index++) begin
                result[index*GF16_BITS +: GF16_BITS] =
                    gf16_mul(vector[index*GF16_BITS +: GF16_BITS], scalar);
            end
            return result;
        end
    endfunction
endpackage
