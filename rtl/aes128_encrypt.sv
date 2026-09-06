`timescale 1ns/1ps
// Iterative, fixed-latency AES-128 encryption core.  The data/key byte order is
// the conventional FIPS-197 order: byte 0 occupies bits [127:120].
module aes128_encrypt (
  input  logic         clk_i,
  input  logic         rst_ni,
  input  logic         zeroize_i,
  input  logic         start_i,
  input  logic [127:0] key_i,
  input  logic [127:0] block_i,
  output logic [127:0] block_o,
  output logic         busy_o,
  output logic         done_o,
  output logic         fault_o
);
  logic [127:0] state_q, state_shadow_q, round_key_q, round_key_shadow_q;
  logic [3:0] round_q;

  function automatic [7:0] xtime(input logic [7:0] a);
    xtime = {a[6:0],1'b0} ^ (8'h1b & {8{a[7]}});
  endfunction

  function automatic [7:0] gm(input logic [7:0] a, input logic [7:0] b);
    logic [7:0] aa, bb, p;
    integer i;
    begin
      aa = a; bb = b; p = 0;
      for (i = 0; i < 8; i = i + 1) begin
        p = p ^ (aa & {8{bb[0]}});
        aa = xtime(aa);
        bb = bb >> 1;
      end
      gm = p;
    end
  endfunction

  function automatic [7:0] sbox(input logic [7:0] a);
    logic [7:0] a2, a4, a8, a16, a32, a64, a128, inv;
    begin
      // a^254 in GF(2^8), with 0 mapping to 0.  This is a fixed network:
      // there are no secret-indexed tables or data-dependent iterations.
      a2   = gm(a, a);
      a4   = gm(a2, a2);
      a8   = gm(a4, a4);
      a16  = gm(a8, a8);
      a32  = gm(a16, a16);
      a64  = gm(a32, a32);
      a128 = gm(a64, a64);
      inv  = gm(gm(gm(gm(gm(gm(a128, a64), a32), a16), a8), a4), a2);
      sbox = inv ^ {inv[6:0],inv[7]} ^ {inv[5:0],inv[7:6]} ^
             {inv[4:0],inv[7:5]} ^ {inv[3:0],inv[7:4]} ^ 8'h63;
    end
  endfunction

  function automatic [7:0] rcon(input logic [3:0] round);
    begin
      case (round)
        1: rcon=8'h01; 2: rcon=8'h02; 3: rcon=8'h04; 4: rcon=8'h08;
        5: rcon=8'h10; 6: rcon=8'h20; 7: rcon=8'h40; 8: rcon=8'h80;
        9: rcon=8'h1b; default: rcon=8'h36;
      endcase
    end
  endfunction

  function automatic [127:0] next_key(input logic [127:0] k,
                                       input logic [3:0] round);
    logic [31:0] w0,w1,w2,w3,t,n0,n1,n2,n3;
    begin
      w0=k[127:96]; w1=k[95:64]; w2=k[63:32]; w3=k[31:0];
      t={sbox(w3[23:16]),sbox(w3[15:8]),sbox(w3[7:0]),sbox(w3[31:24])};
      t[31:24]=t[31:24]^rcon(round);
      n0=w0^t; n1=w1^n0; n2=w2^n1; n3=w3^n2;
      next_key={n0,n1,n2,n3};
    end
  endfunction

  function automatic [127:0] aes_round(input logic [127:0] s,
                                        input logic [127:0] rk,
                                        input logic final_round);
    logic [7:0] x[0:15];
    logic [7:0] y[0:15];
    logic [7:0] z[0:15];
    logic [127:0] packed_state;
    integer i,c;
    begin
      for (i=0;i<16;i=i+1) x[i]=s[127-i*8 -: 8];
      // SubBytes and ShiftRows (state index = 4*column + row).
      for (c=0;c<4;c=c+1) begin
        y[4*c+0]=sbox(x[4*c+0]);
        y[4*c+1]=sbox(x[4*((c+1)%4)+1]);
        y[4*c+2]=sbox(x[4*((c+2)%4)+2]);
        y[4*c+3]=sbox(x[4*((c+3)%4)+3]);
      end
      for (c=0;c<4;c=c+1) begin
        if (final_round) begin
          z[4*c+0]=y[4*c+0]; z[4*c+1]=y[4*c+1];
          z[4*c+2]=y[4*c+2]; z[4*c+3]=y[4*c+3];
        end else begin
          z[4*c+0]=gm(y[4*c+0],8'h02)^gm(y[4*c+1],8'h03)^y[4*c+2]^y[4*c+3];
          z[4*c+1]=y[4*c+0]^gm(y[4*c+1],8'h02)^gm(y[4*c+2],8'h03)^y[4*c+3];
          z[4*c+2]=y[4*c+0]^y[4*c+1]^gm(y[4*c+2],8'h02)^gm(y[4*c+3],8'h03);
          z[4*c+3]=gm(y[4*c+0],8'h03)^y[4*c+1]^y[4*c+2]^gm(y[4*c+3],8'h02);
        end
      end
      packed_state='0;
      for (i=0;i<16;i=i+1) packed_state[127-i*8 -: 8]=z[i];
      aes_round=packed_state^rk;
    end
  endfunction

  logic [127:0] next_round_key_w, next_state_w;
  assign next_round_key_w = next_key(round_key_q, round_q);
  assign next_state_w = aes_round(state_q, next_round_key_w, round_q==10);

  always_ff @(posedge clk_i or negedge rst_ni) begin
    if (!rst_ni) begin
      state_q <= '0;state_shadow_q<='0;round_key_q <= '0;round_key_shadow_q<='0;round_q <= '0;
      block_o <= '0; busy_o <= 1'b0; done_o <= 1'b0;fault_o<=1'b0;
    end else begin
      done_o <= 1'b0;
      if(zeroize_i) begin
        state_q<='0;state_shadow_q<='0;round_key_q<='0;round_key_shadow_q<='0;
        round_q<='0;block_o<='0;busy_o<=0;done_o<=0;fault_o<=0;
      end else if(busy_o && (state_q!=state_shadow_q || round_key_q!=round_key_shadow_q)) begin
        state_q<='0;state_shadow_q<='0;round_key_q<='0;round_key_shadow_q<='0;
        block_o<='0;busy_o<=0;fault_o<=1;
      end else if (start_i && !busy_o) begin
        state_q <= block_i ^ key_i;
        state_shadow_q <= block_i ^ key_i;
        round_key_q <= key_i;
        round_key_shadow_q <= key_i;
        round_q <= 1;
        busy_o <= 1'b1;
        fault_o<=1'b0;
      end else if (busy_o) begin
        state_q <= next_state_w;
        state_shadow_q <= aes_round(state_shadow_q,next_key(round_key_shadow_q,round_q),round_q==10);
        round_key_q <= next_round_key_w;
        round_key_shadow_q <= next_key(round_key_shadow_q,round_q);
        if (round_q == 10) begin
          block_o <= next_state_w;
          busy_o <= 1'b0;
          done_o <= 1'b1;
          round_q <= '0;
        end else round_q <= round_q + 1'b1;
      end
    end
  end
endmodule
