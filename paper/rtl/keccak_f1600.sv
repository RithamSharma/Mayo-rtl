`timescale 1ns/1ps

// Keccak-f[1600], one round per cycle. Lane 0 is state_i[63:0], and bytes
// inside every lane use the little-endian ordering required by FIPS 202.
module keccak_f1600 (
  input  logic          clk_i,
  input  logic          rst_ni,
  input  logic          start_i,
  input  logic [1599:0] state_i,
  output logic [1599:0] state_o,
  output logic          busy_o,
  output logic          done_o
);
  logic [1599:0] state_q;
  logic [4:0] round_q;

  function automatic logic [63:0] rotate_left64(
    input logic [63:0] value,
    input integer amount
  );
    begin
      if (amount == 0) rotate_left64 = value;
      else rotate_left64 = (value << amount) | (value >> (64-amount));
    end
  endfunction

  function automatic logic [63:0] round_constant(input integer round_i);
    begin
      case (round_i)
         0: round_constant=64'h0000000000000001;
         1: round_constant=64'h0000000000008082;
         2: round_constant=64'h800000000000808a;
         3: round_constant=64'h8000000080008000;
         4: round_constant=64'h000000000000808b;
         5: round_constant=64'h0000000080000001;
         6: round_constant=64'h8000000080008081;
         7: round_constant=64'h8000000000008009;
         8: round_constant=64'h000000000000008a;
         9: round_constant=64'h0000000000000088;
        10: round_constant=64'h0000000080008009;
        11: round_constant=64'h000000008000000a;
        12: round_constant=64'h000000008000808b;
        13: round_constant=64'h800000000000008b;
        14: round_constant=64'h8000000000008089;
        15: round_constant=64'h8000000000008003;
        16: round_constant=64'h8000000000008002;
        17: round_constant=64'h8000000000000080;
        18: round_constant=64'h000000000000800a;
        19: round_constant=64'h800000008000000a;
        20: round_constant=64'h8000000080008081;
        21: round_constant=64'h8000000000008080;
        22: round_constant=64'h0000000080000001;
        default: round_constant=64'h8000000080008008;
      endcase
    end
  endfunction

  function automatic integer rho_offset(input integer x, input integer y);
    begin
      case (x + 5*y)
         0: rho_offset=0;   1: rho_offset=1;   2: rho_offset=62;
         3: rho_offset=28;  4: rho_offset=27;  5: rho_offset=36;
         6: rho_offset=44;  7: rho_offset=6;   8: rho_offset=55;
         9: rho_offset=20; 10: rho_offset=3;  11: rho_offset=10;
        12: rho_offset=43; 13: rho_offset=25; 14: rho_offset=39;
        15: rho_offset=41; 16: rho_offset=45; 17: rho_offset=15;
        18: rho_offset=21; 19: rho_offset=8;  20: rho_offset=18;
        21: rho_offset=2;  22: rho_offset=61; 23: rho_offset=56;
        default: rho_offset=14;
      endcase
    end
  endfunction

  function automatic logic [1599:0] keccak_round(
    input logic [1599:0] state,
    input integer round_i
  );
    logic [63:0] a [0:24];
    logic [63:0] b [0:24];
    logic [63:0] c [0:4];
    logic [63:0] d [0:4];
    logic [1599:0] result;
    integer x;
    integer y;
    begin
      for (y = 0; y < 5; y = y + 1)
        for (x = 0; x < 5; x = x + 1)
          a[x+5*y] = state[64*(x+5*y) +: 64];
      for (x = 0; x < 5; x = x + 1)
        c[x] = a[x] ^ a[x+5] ^ a[x+10] ^ a[x+15] ^ a[x+20];
      for (x = 0; x < 5; x = x + 1)
        d[x] = c[(x+4)%5] ^ rotate_left64(c[(x+1)%5], 1);
      for (y = 0; y < 5; y = y + 1)
        for (x = 0; x < 5; x = x + 1)
          a[x+5*y] = a[x+5*y] ^ d[x];
      for (y = 0; y < 5; y = y + 1)
        for (x = 0; x < 5; x = x + 1)
          b[y + 5*((2*x+3*y)%5)] =
            rotate_left64(a[x+5*y], rho_offset(x,y));
      for (y = 0; y < 5; y = y + 1)
        for (x = 0; x < 5; x = x + 1)
          a[x+5*y] = b[x+5*y] ^
            ((~b[((x+1)%5)+5*y]) & b[((x+2)%5)+5*y]);
      a[0] = a[0] ^ round_constant(round_i);
      result = '0;
      for (y = 0; y < 5; y = y + 1)
        for (x = 0; x < 5; x = x + 1)
          result[64*(x+5*y) +: 64] = a[x+5*y];
      keccak_round = result;
    end
  endfunction

  always_ff @(posedge clk_i or negedge rst_ni) begin
    if (!rst_ni) begin
      state_q <= '0;
      state_o <= '0;
      round_q <= '0;
      busy_o  <= 1'b0;
      done_o  <= 1'b0;
    end else begin
      done_o <= 1'b0;
      if (start_i && !busy_o) begin
        state_q <= state_i;
        round_q <= '0;
        busy_o  <= 1'b1;
      end else if (busy_o) begin
        state_q <= keccak_round(state_q, round_q);
        if (round_q == 5'd23) begin
          state_o <= keccak_round(state_q, round_q);
          busy_o  <= 1'b0;
          done_o  <= 1'b1;
        end else begin
          round_q <= round_q + 1'b1;
        end
      end
    end
  end
endmodule
