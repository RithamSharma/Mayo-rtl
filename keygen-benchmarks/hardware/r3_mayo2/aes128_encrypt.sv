`timescale 1ns/1ps

module aes128_encrypt (
    input  logic [127:0] key,
    input  logic [127:0] plaintext,
    output logic [127:0] ciphertext
);
    localparam logic [7:0] AES_INV_EXPONENT = 8'hfe;
    localparam logic [7:0] AES_AFFINE_CONSTANT = 8'h63;

    function automatic logic [7:0] xtime(input logic [7:0] value);
        return {value[6:0], 1'b0} ^ (8'h1b & {8{value[7]}});
    endfunction

    function automatic logic [7:0] gf256_mul(
        input logic [7:0] left,
        input logic [7:0] right
    );
        logic [7:0] a;
        logic [7:0] b;
        logic [7:0] product;
        begin
            a = left;
            b = right;
            product = '0;
            for (int unsigned i = 0; i < 8; i++) begin
                if (b[0]) begin
                    product ^= a;
                end
                a = xtime(a);
                b >>= 1;
            end
            return product;
        end
    endfunction

    function automatic logic [7:0] aes_sbox(input logic [7:0] value);
        logic [7:0] inverse;
        logic [7:0] power;
        logic [7:0] affine;
        begin
            if (value == 0) begin
                inverse = 0;
            end else begin
                inverse = 1;
                power = value;
                for (int unsigned bit_index = 0; bit_index < 8; bit_index++) begin
                    if (AES_INV_EXPONENT[bit_index]) begin
                        inverse = gf256_mul(inverse, power);
                    end
                    power = gf256_mul(power, power);
                end
            end
            for (int unsigned bit_index = 0; bit_index < 8; bit_index++) begin
                affine[bit_index] = inverse[bit_index]
                    ^ inverse[(bit_index + 4) % 8]
                    ^ inverse[(bit_index + 5) % 8]
                    ^ inverse[(bit_index + 6) % 8]
                    ^ inverse[(bit_index + 7) % 8]
                    ^ AES_AFFINE_CONSTANT[bit_index];
            end
            return affine;
        end
    endfunction

    function automatic logic [127:0] sub_bytes(input logic [127:0] state_in);
        logic [127:0] state_out;
        begin
            for (int unsigned index = 0; index < 16; index++) begin
                state_out[127 - 8*index -: 8] = aes_sbox(state_in[127 - 8*index -: 8]);
            end
            return state_out;
        end
    endfunction

    function automatic logic [127:0] shift_rows(input logic [127:0] state_in);
        logic [127:0] state_out;
        int unsigned source;
        begin
            for (int unsigned column = 0; column < 4; column++) begin
                for (int unsigned row = 0; row < 4; row++) begin
                    source = 4 * ((column + row) % 4) + row;
                    state_out[127 - 8*(4*column + row) -: 8] =
                        state_in[127 - 8*source -: 8];
                end
            end
            return state_out;
        end
    endfunction

    function automatic logic [127:0] mix_columns(input logic [127:0] state_in);
        logic [127:0] state_out;
        logic [7:0] a0;
        logic [7:0] a1;
        logic [7:0] a2;
        logic [7:0] a3;
        begin
            for (int unsigned column = 0; column < 4; column++) begin
                a0 = state_in[127 - 8*(4*column) -: 8];
                a1 = state_in[127 - 8*(4*column + 1) -: 8];
                a2 = state_in[127 - 8*(4*column + 2) -: 8];
                a3 = state_in[127 - 8*(4*column + 3) -: 8];
                state_out[127 - 8*(4*column) -: 8] = xtime(a0) ^ (xtime(a1) ^ a1) ^ a2 ^ a3;
                state_out[127 - 8*(4*column + 1) -: 8] = a0 ^ xtime(a1) ^ (xtime(a2) ^ a2) ^ a3;
                state_out[127 - 8*(4*column + 2) -: 8] = a0 ^ a1 ^ xtime(a2) ^ (xtime(a3) ^ a3);
                state_out[127 - 8*(4*column + 3) -: 8] = (xtime(a0) ^ a0) ^ a1 ^ a2 ^ xtime(a3);
            end
            return state_out;
        end
    endfunction

    function automatic logic [7:0] round_constant(input int unsigned round_index);
        logic [7:0] value;
        begin
            value = 1;
            for (int unsigned index = 1; index < round_index; index++) begin
                value = xtime(value);
            end
            return value;
        end
    endfunction

    function automatic logic [127:0] next_round_key(
        input logic [127:0] current_key,
        input int unsigned round_index
    );
        logic [31:0] w0;
        logic [31:0] w1;
        logic [31:0] w2;
        logic [31:0] w3;
        logic [31:0] transformed;
        logic [31:0] n0;
        logic [31:0] n1;
        logic [31:0] n2;
        logic [31:0] n3;
        begin
            {w0, w1, w2, w3} = current_key;
            transformed = {
                aes_sbox(w3[23:16]), aes_sbox(w3[15:8]),
                aes_sbox(w3[7:0]), aes_sbox(w3[31:24])
            } ^ {round_constant(round_index), 24'h0};
            n0 = w0 ^ transformed;
            n1 = w1 ^ n0;
            n2 = w2 ^ n1;
            n3 = w3 ^ n2;
            return {n0, n1, n2, n3};
        end
    endfunction

    always_comb begin
        logic [127:0] state;
        logic [127:0] round_key;

        state = plaintext ^ key;
        round_key = key;
        for (int unsigned round_index = 1; round_index <= 10; round_index++) begin
            round_key = next_round_key(round_key, round_index);
            state = shift_rows(sub_bytes(state));
            if (round_index != 10) begin
                state = mix_columns(state);
            end
            state ^= round_key;
        end
        ciphertext = state;
    end
endmodule
