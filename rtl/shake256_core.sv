`timescale 1ns/1ps
// Streaming SHAKE-256 (FIPS 202), 1088-bit rate, one Keccak-f[1600] round per
// cycle.  Bytes are absorbed/squeezed in Keccak's little-endian lane order.
// Pulse start_i with the desired output byte count, stream zero or more input
// bytes, then pulse finalize_i.  in_ready_o prevents input during permutations.
module shake256_core #(
  parameter integer OUT_LEN_W = 16
) (
  input  logic                 clk_i,
  input  logic                 rst_ni,
  input  logic                 zeroize_i,
  input  logic                 start_i,
  input  logic [OUT_LEN_W-1:0] out_len_i,
  input  logic                 in_valid_i,
  output logic                 in_ready_o,
  input  logic [7:0]           in_byte_i,
  input  logic                 finalize_i,
  output logic                 out_valid_o,
  input  logic                 out_ready_i,
  output logic [7:0]           out_byte_o,
  output logic                 busy_o,
  output logic                 done_o
);
  localparam integer RATE_BYTES = 136;
  localparam logic [7:0] RATE_LAST = RATE_BYTES-1;
  typedef enum logic [2:0] {IDLE, ABSORB, PERMUTE, SQUEEZE} state_e;
  state_e phase_q;
  logic [1599:0] sponge_q;
  logic [7:0] byte_pos_q;
  logic [4:0] round_q;
  logic [OUT_LEN_W-1:0] remaining_q;
  logic permute_to_squeeze_q;

  function automatic [63:0] rol64(input logic [63:0] a,
                                   input integer n);
    begin
      if (n == 0) rol64 = a;
      else rol64 = (a << n) | (a >> (64-n));
    end
  endfunction

  function automatic integer rho(input integer i);
    begin
      case(i)
        0:rho=0; 1:rho=1; 2:rho=62; 3:rho=28; 4:rho=27;
        5:rho=36; 6:rho=44; 7:rho=6; 8:rho=55; 9:rho=20;
        10:rho=3; 11:rho=10; 12:rho=43; 13:rho=25; 14:rho=39;
        15:rho=41; 16:rho=45; 17:rho=15; 18:rho=21; 19:rho=8;
        20:rho=18; 21:rho=2; 22:rho=61; 23:rho=56; default:rho=14;
      endcase
    end
  endfunction

  function automatic [63:0] rc(input logic [4:0] r);
    begin
      case(r)
        0:rc=64'h0000000000000001; 1:rc=64'h0000000000008082;
        2:rc=64'h800000000000808a; 3:rc=64'h8000000080008000;
        4:rc=64'h000000000000808b; 5:rc=64'h0000000080000001;
        6:rc=64'h8000000080008081; 7:rc=64'h8000000000008009;
        8:rc=64'h000000000000008a; 9:rc=64'h0000000000000088;
        10:rc=64'h0000000080008009; 11:rc=64'h000000008000000a;
        12:rc=64'h000000008000808b; 13:rc=64'h800000000000008b;
        14:rc=64'h8000000000008089; 15:rc=64'h8000000000008003;
        16:rc=64'h8000000000008002; 17:rc=64'h8000000000000080;
        18:rc=64'h000000000000800a; 19:rc=64'h800000008000000a;
        20:rc=64'h8000000080008081; 21:rc=64'h8000000000008080;
        22:rc=64'h0000000080000001; default:rc=64'h8000000080008008;
      endcase
    end
  endfunction

  function automatic [1599:0] keccak_round(input logic [1599:0] s,
                                            input logic [4:0] r);
    logic [63:0] a[0:24];
    logic [63:0] b[0:24];
    logic [63:0] c[0:4];
    logic [63:0] d[0:4];
    logic [1599:0] result;
    integer x,y,i;
    logic [4:0] dst;
    begin
      for(i=0;i<25;i=i+1) a[i]=s[i*64 +: 64];
      for(x=0;x<5;x=x+1)
        c[x]=a[x]^a[x+5]^a[x+10]^a[x+15]^a[x+20];
      for(x=0;x<5;x=x+1) d[x]=c[(x+4)%5]^rol64(c[(x+1)%5],1);
      for(y=0;y<5;y=y+1)
        for(x=0;x<5;x=x+1) a[x+5*y]=a[x+5*y]^d[x];
      for(y=0;y<5;y=y+1)
        for(x=0;x<5;x=x+1) begin
          dst=y+5*((2*x+3*y)%5);
          b[dst]=rol64(a[x+5*y],rho(x+5*y));
        end
      for(y=0;y<5;y=y+1)
        for(x=0;x<5;x=x+1)
          a[x+5*y]=b[x+5*y]^((~b[((x+1)%5)+5*y])&b[((x+2)%5)+5*y]);
      a[0]=a[0]^rc(r);
      result='0;
      for(i=0;i<25;i=i+1) result[i*64 +:64]=a[i];
      keccak_round=result;
    end
  endfunction

  assign in_ready_o = phase_q == ABSORB;
  assign out_valid_o = phase_q == SQUEEZE && remaining_q != 0;
  assign out_byte_o = sponge_q[byte_pos_q*8 +: 8];
  assign busy_o = phase_q != IDLE;

  always_ff @(posedge clk_i or negedge rst_ni) begin
    if (!rst_ni) begin
      phase_q<=IDLE; sponge_q<='0; byte_pos_q<='0; round_q<='0;
      remaining_q<='0; permute_to_squeeze_q<=1'b0; done_o<=1'b0;
    end else begin
      done_o<=1'b0;
      if(zeroize_i) begin
        phase_q<=IDLE;sponge_q<='0;byte_pos_q<=0;round_q<=0;remaining_q<=0;
        permute_to_squeeze_q<=0;
      end else case(phase_q)
        IDLE: if(start_i) begin
          sponge_q<='0; byte_pos_q<=0; remaining_q<=out_len_i; phase_q<=ABSORB;
        end
        ABSORB: begin
          if(in_valid_i) begin
            sponge_q[byte_pos_q*8 +:8] <= sponge_q[byte_pos_q*8 +:8]^in_byte_i;
            if(byte_pos_q==RATE_LAST) begin
              byte_pos_q<=0; round_q<=0; permute_to_squeeze_q<=1'b0; phase_q<=PERMUTE;
            end else byte_pos_q<=byte_pos_q+1'b1;
          end
          if(finalize_i && !in_valid_i) begin
            // SHAKE domain separator 0x1f and multi-rate final bit 0x80.
            sponge_q[byte_pos_q*8 +:8] <= sponge_q[byte_pos_q*8 +:8]^8'h1f;
            sponge_q[(RATE_BYTES-1)*8 +:8] <=
              sponge_q[(RATE_BYTES-1)*8 +:8] ^ 8'h80;
            byte_pos_q<=0; round_q<=0; permute_to_squeeze_q<=1'b1; phase_q<=PERMUTE;
          end
        end
        PERMUTE: begin
          sponge_q<=keccak_round(sponge_q,round_q);
          if(round_q==23) begin
            round_q<=0; byte_pos_q<=0;
            if (permute_to_squeeze_q) phase_q<=SQUEEZE;
            else phase_q<=ABSORB;
          end else round_q<=round_q+1'b1;
        end
        SQUEEZE: if(out_valid_o && out_ready_i) begin
          remaining_q<=remaining_q-1'b1;
          if(remaining_q==1) begin
            phase_q<=IDLE; done_o<=1'b1; byte_pos_q<=0;
          end else if(byte_pos_q==RATE_LAST) begin
            byte_pos_q<=0; round_q<=0; permute_to_squeeze_q<=1'b1; phase_q<=PERMUTE;
          end else byte_pos_q<=byte_pos_q+1'b1;
        end
        default: phase_q<=IDLE;
      endcase
    end
  end
endmodule
