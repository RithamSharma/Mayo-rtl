// AES round function, shared by the iterative or unrolled implementation.
// Byte zero is bits [7:0]; AES state byte index = row + 4*column.
// All logic is combinational: the surrounding engine determines latency.
module aes_round(
    input wire [127:0] state_in, key,
    input wire final_round,
    output wire [127:0] state_out
);
    wire [127:0] sub,shifted,mixed;
    aes_sbox #(.N(16)) sbox(.x(state_in),.y(sub));
    // ShiftRows moves row r left by r positions across four columns.
    genvar r,c;
    generate for(c=0;c<4;c=c+1) begin: column
        for(r=0;r<4;r=r+1) begin: row
            assign shifted[8*(4*c+r)+:8]=sub[8*(4*((c+r)%4)+r)+:8];
        end
        // MixColumns uses multiplication by x modulo AES polynomial 0x11b.
        function automatic [7:0] xt(input [7:0] a);
            xt=(a<<1)^(a[7]?8'h1b:8'h00);
        endfunction
        wire [7:0] a=shifted[32*c+:8];
        wire [7:0] b=shifted[32*c+8+:8];
        wire [7:0] d=shifted[32*c+16+:8];
        wire [7:0] e=shifted[32*c+24+:8];
        wire [7:0] t=a^b^d^e;
        // Equivalent to the standard 2/3/1/1 AES mixing matrix.
        assign mixed[32*c+:32]={e^t^xt(e^a),d^t^xt(d^e),b^t^xt(b^d),a^t^xt(a^b)};
    end endgenerate
    // The tenth round omits MixColumns, but still applies AddRoundKey.
    assign state_out=(final_round?shifted:mixed)^key;
endmodule

// Generate the 11 AES-128 round keys once, before starting any block.
// Round key 0 is the raw public seed; rounds 1..10 are produced sequentially.
// The flattened output enables each pipeline stage to use a constant slice.
module aes_key_expand(input wire clk,rst,clear,start,
    input wire [127:0] key,
    output reg valid, output reg [1407:0] keys);
    reg [127:0] current;
    reg [7:0] rcon;
    reg [3:0] round_q;
    reg busy;
    wire [31:0] subrot;
    // RotWord swaps the four bytes of the final word before SubWord.
    aes_sbox #(.N(4)) sbox(.x({current[103:96],current[127:120],current[119:112],current[111:104]}),.y(subrot));
    wire [31:0] w0=current[31:0]^subrot^{24'b0,rcon};
    wire [31:0] w1=current[63:32]^w0;
    wire [31:0] w2=current[95:64]^w1;
    wire [31:0] w3=current[127:96]^w2;
    wire [127:0] next_key={w3,w2,w1,w0};
    always @(posedge clk) begin
        if(rst||clear) begin
            // The public key is not secret, but stale schedules must not escape.
            keys<=0; current<=0; rcon<=0; round_q<=0; busy<=0; valid<=0;
        end else if(start) begin
            keys[127:0]<=key; current<=key; rcon<=1; round_q<=1;
            busy<=1; valid<=0;
        end else if(busy) begin
            keys[128*int'(round_q)+:128]<=next_key;
            current<=next_key; rcon<=(rcon<<1)^(rcon[7]?8'h1b:8'h00);
            if(round_q==10) begin
                busy<=0; valid<=1; // all eleven keys immutable until clear/start
            end else round_q<=round_q+1'b1;
        end
    end
endmodule
