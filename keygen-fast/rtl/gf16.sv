// GF(16) arithmetic for Round-1 MAYO: polynomial basis, modulus x^4+x+1.
// Nibble bit j is the coefficient of x^j, never an integer magnitude.
module gf16_mul(input wire [3:0] a,b, output wire [3:0] y);
    // Carryless partial products: each coefficient is XOR of AND terms.
    wire [6:0] c;
    assign c[0]=a[0]&b[0];
    assign c[1]=(a[1]&b[0])^(a[0]&b[1]);
    assign c[2]=(a[2]&b[0])^(a[1]&b[1])^(a[0]&b[2]);
    assign c[3]=(a[3]&b[0])^(a[2]&b[1])^(a[1]&b[2])^(a[0]&b[3]);
    assign c[4]=(a[3]&b[1])^(a[2]&b[2])^(a[1]&b[3]);
    assign c[5]=(a[3]&b[2])^(a[2]&b[3]);
    assign c[6]=a[3]&b[3];
    // Substitute x^4=x+1, x^5=x²+x and x^6=x³+x².
    assign y={c[3]^c[6],c[2]^c[5]^c[6],c[1]^c[4]^c[5],c[0]^c[4]};
endmodule

// One precompute network per shared scalar, rather than per field lane.
module gf16_scalar_precompute(input wire [3:0] s, output wire [15:0] basis);
    // Shift and reduce x times the coefficient; feedback from bit 3.
    function automatic [3:0] xt(input [3:0] a);
        xt={a[2:1],a[0]^a[3],a[3]};
    endfunction
    assign basis[3:0]=s;                     // x^0 * s
    assign basis[7:4]=xt(s);                  // x^1 * s
    assign basis[11:8]=xt(basis[7:4]);        // x^2 * s
    assign basis[15:12]=xt(basis[11:8]);      // x^3 * s
endmodule

// Combinational, vector-wide MAC. The caller owns the register and enable.
// SHARED=0 uses a direct polynomial multiplier; SHARED=1 shares reduced basis.
// FUSED=0 describes product then XOR; FUSED=1 expresses the MAC inline.
// Tools may merge equivalent logic: no area benefit is assumed without synthesis.
module gf16_vector_mac #(
    parameter integer LANES=16,
    parameter integer SHARED=1,
    parameter integer FUSED=1
)(
    input wire [3:0] s,
    input wire [4*LANES-1:0] p,acc,
    output wire [4*LANES-1:0] y
);
    wire [15:0] basis;
    gf16_scalar_precompute pre(.s(s),.basis(basis));
    genvar h;
    generate for(h=0;h<LANES;h=h+1) begin: lane
        // The nibble selects four scalar multiples; no carry can cross lanes.
        wire [3:0] v=p[4*h+:4];
        wire [3:0] z=acc[4*h+:4];
        if((SHARED!=0) && (FUSED!=0)) begin: fused_shared
            assign y[4*h+:4]=z^({4{v[0]}}&basis[3:0])^
                ({4{v[1]}}&basis[7:4])^({4{v[2]}}&basis[11:8])^
                ({4{v[3]}}&basis[15:12]);
        end else if(SHARED!=0) begin: separate_shared
            wire [3:0] product=({4{v[0]}}&basis[3:0])^
                ({4{v[1]}}&basis[7:4])^({4{v[2]}}&basis[11:8])^
                ({4{v[3]}}&basis[15:12]);
            assign y[4*h+:4]=z^product;
        end else if(FUSED!=0) begin: fused_direct
            // Integrate the reduced product with the existing accumulator.
            // The direct reference multiplier is independent of scalar basis.
            wire [6:0] c;
            assign c[0]=v[0]&s[0];
            assign c[1]=(v[1]&s[0])^(v[0]&s[1]);
            assign c[2]=(v[2]&s[0])^(v[1]&s[1])^(v[0]&s[2]);
            assign c[3]=(v[3]&s[0])^(v[2]&s[1])^(v[1]&s[2])^(v[0]&s[3]);
            assign c[4]=(v[3]&s[1])^(v[2]&s[2])^(v[1]&s[3]);
            assign c[5]=(v[3]&s[2])^(v[2]&s[3]);
            assign c[6]=v[3]&s[3];
            assign y[4*h+:4]={z[3]^c[3]^c[6],z[2]^c[2]^c[5]^c[6],
                z[1]^c[1]^c[4]^c[5],z[0]^c[0]^c[4]};
        end else begin: separate_direct
            wire [3:0] product;
            gf16_mul m(.a(s),.b(v),.y(product));
            assign y[4*h+:4]=z^product;
        end
    end endgenerate
endmodule

// Byte 0 is bits 7:0 in the input stream. Each bit plane holds 64 coefficients.
// Internal nibble h occupies bits 4h+3:4h. Both networks are only wiring.
module bitslice_decode(input wire [255:0] planes, output wire [255:0] nibbles);
    genvar h,b;
    generate for(h=0;h<64;h=h+1) begin: f
        for(b=0;b<4;b=b+1) begin: bit_plane
            assign nibbles[4*h+b]=planes[64*b+h];
        end
    end endgenerate
endmodule
module bitslice_encode(input wire [255:0] nibbles, output wire [255:0] planes);
    genvar h,b;
    generate for(h=0;h<64;h=h+1) begin: f
        for(b=0;b<4;b=b+1) begin: bit_plane
            assign planes[64*b+h]=nibbles[4*h+b];
        end
    end endgenerate
endmodule
