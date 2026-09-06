package mayo_crypto_pkg;
  typedef byte unsigned byte_array_t[];
  typedef logic [3:0] nibble_array_t[];

  function automatic logic [63:0] rotl64(input logic [63:0] x, input int n);
    if (n == 0) return x;
    return (x << n) | (x >> (64-n));
  endfunction

  function automatic logic [63:0] keccak_rc(input int r);
    case (r)
       0:return 64'h0000000000000001;  1:return 64'h0000000000008082;
       2:return 64'h800000000000808a;  3:return 64'h8000000080008000;
       4:return 64'h000000000000808b;  5:return 64'h0000000080000001;
       6:return 64'h8000000080008081;  7:return 64'h8000000000008009;
       8:return 64'h000000000000008a;  9:return 64'h0000000000000088;
      10:return 64'h0000000080008009; 11:return 64'h000000008000000a;
      12:return 64'h000000008000808b; 13:return 64'h800000000000008b;
      14:return 64'h8000000000008089; 15:return 64'h8000000000008003;
      16:return 64'h8000000000008002; 17:return 64'h8000000000000080;
      18:return 64'h000000000000800a; 19:return 64'h800000008000000a;
      20:return 64'h8000000080008081; 21:return 64'h8000000000008080;
      22:return 64'h0000000080000001; default:return 64'h8000000080008008;
    endcase
  endfunction

  function automatic int keccak_rho(input int x, input int y);
    case (x+5*y)
       0:return 0; 1:return 1; 2:return 62; 3:return 28; 4:return 27;
       5:return 36; 6:return 44; 7:return 6; 8:return 55; 9:return 20;
      10:return 3; 11:return 10; 12:return 43; 13:return 25; 14:return 39;
      15:return 41; 16:return 45; 17:return 15; 18:return 21; 19:return 8;
      20:return 18; 21:return 2; 22:return 61; 23:return 56; default:return 14;
    endcase
  endfunction

  function automatic logic [1599:0] keccak_f1600_ref(input logic [1599:0] state_in);
    logic [63:0] a[0:24], b[0:24], c[0:4], d[0:4];
    logic [1599:0] result;
    int rnd, x, y;
    for (y=0; y<5; y++) for (x=0; x<5; x++) a[x+5*y]=state_in[64*(x+5*y)+:64];
    for (rnd=0; rnd<24; rnd++) begin
      for (x=0; x<5; x++) c[x]=a[x]^a[x+5]^a[x+10]^a[x+15]^a[x+20];
      for (x=0; x<5; x++) d[x]=c[(x+4)%5]^rotl64(c[(x+1)%5],1);
      for (y=0; y<5; y++) for (x=0; x<5; x++) a[x+5*y]^=d[x];
      for (y=0; y<5; y++) for (x=0; x<5; x++)
        b[y+5*((2*x+3*y)%5)]=rotl64(a[x+5*y],keccak_rho(x,y));
      for (y=0; y<5; y++) for (x=0; x<5; x++)
        a[x+5*y]=b[x+5*y]^((~b[((x+1)%5)+5*y])&b[((x+2)%5)+5*y]);
      a[0]^=keccak_rc(rnd);
    end
    result='0;
    for (y=0; y<5; y++) for (x=0; x<5; x++) result[64*(x+5*y)+:64]=a[x+5*y];
    return result;
  endfunction

  task automatic shake256(input byte_array_t message, input int out_len,
                           output byte_array_t digest);
    logic [1599:0] state;
    int i, pos, take, out_pos;
    digest = new[out_len];
    state='0;
    pos=0;
    while (message.size()-pos >= 136) begin
      for (i=0; i<136; i++) begin
        state[8*i+:8]^=message[pos+i];
      end
      state=keccak_f1600_ref(state);
      pos+=136;
    end
    for (i=0; i<message.size()-pos; i++) begin
      state[8*i+:8]^=message[pos+i];
    end
    i=message.size()-pos;
    state[8*i+:8]^=8'h1f;
    state[8*135+:8]^=8'h80;
    state=keccak_f1600_ref(state);
    out_pos=0;
    while (out_pos<out_len) begin
      take=(out_len-out_pos<136)?out_len-out_pos:136;
      for (i=0; i<take; i++) digest[out_pos+i]=state[8*i+:8];
      out_pos+=take;
      if (out_pos<out_len) state=keccak_f1600_ref(state);
    end
  endtask

  function automatic byte unsigned xtime8(input byte unsigned x);
    return byte'((x<<1)^((x[7])?8'h1b:8'h00));
  endfunction
  function automatic byte unsigned gf256_mul(input byte unsigned a, input byte unsigned b);
    byte unsigned x,y,r;
    int i;
    x=a; y=b; r=0;
    for(i=0;i<8;i++) begin if(y[0]) r^=x; x=xtime8(x); y>>=1; end
    return r;
  endfunction
  function automatic byte unsigned aes_sbox(input byte unsigned a);
    case (a)
      8'h00: return 8'h63;
      8'h01: return 8'h7c;
      8'h02: return 8'h77;
      8'h03: return 8'h7b;
      8'h04: return 8'hf2;
      8'h05: return 8'h6b;
      8'h06: return 8'h6f;
      8'h07: return 8'hc5;
      8'h08: return 8'h30;
      8'h09: return 8'h01;
      8'h0a: return 8'h67;
      8'h0b: return 8'h2b;
      8'h0c: return 8'hfe;
      8'h0d: return 8'hd7;
      8'h0e: return 8'hab;
      8'h0f: return 8'h76;
      8'h10: return 8'hca;
      8'h11: return 8'h82;
      8'h12: return 8'hc9;
      8'h13: return 8'h7d;
      8'h14: return 8'hfa;
      8'h15: return 8'h59;
      8'h16: return 8'h47;
      8'h17: return 8'hf0;
      8'h18: return 8'had;
      8'h19: return 8'hd4;
      8'h1a: return 8'ha2;
      8'h1b: return 8'haf;
      8'h1c: return 8'h9c;
      8'h1d: return 8'ha4;
      8'h1e: return 8'h72;
      8'h1f: return 8'hc0;
      8'h20: return 8'hb7;
      8'h21: return 8'hfd;
      8'h22: return 8'h93;
      8'h23: return 8'h26;
      8'h24: return 8'h36;
      8'h25: return 8'h3f;
      8'h26: return 8'hf7;
      8'h27: return 8'hcc;
      8'h28: return 8'h34;
      8'h29: return 8'ha5;
      8'h2a: return 8'he5;
      8'h2b: return 8'hf1;
      8'h2c: return 8'h71;
      8'h2d: return 8'hd8;
      8'h2e: return 8'h31;
      8'h2f: return 8'h15;
      8'h30: return 8'h04;
      8'h31: return 8'hc7;
      8'h32: return 8'h23;
      8'h33: return 8'hc3;
      8'h34: return 8'h18;
      8'h35: return 8'h96;
      8'h36: return 8'h05;
      8'h37: return 8'h9a;
      8'h38: return 8'h07;
      8'h39: return 8'h12;
      8'h3a: return 8'h80;
      8'h3b: return 8'he2;
      8'h3c: return 8'heb;
      8'h3d: return 8'h27;
      8'h3e: return 8'hb2;
      8'h3f: return 8'h75;
      8'h40: return 8'h09;
      8'h41: return 8'h83;
      8'h42: return 8'h2c;
      8'h43: return 8'h1a;
      8'h44: return 8'h1b;
      8'h45: return 8'h6e;
      8'h46: return 8'h5a;
      8'h47: return 8'ha0;
      8'h48: return 8'h52;
      8'h49: return 8'h3b;
      8'h4a: return 8'hd6;
      8'h4b: return 8'hb3;
      8'h4c: return 8'h29;
      8'h4d: return 8'he3;
      8'h4e: return 8'h2f;
      8'h4f: return 8'h84;
      8'h50: return 8'h53;
      8'h51: return 8'hd1;
      8'h52: return 8'h00;
      8'h53: return 8'hed;
      8'h54: return 8'h20;
      8'h55: return 8'hfc;
      8'h56: return 8'hb1;
      8'h57: return 8'h5b;
      8'h58: return 8'h6a;
      8'h59: return 8'hcb;
      8'h5a: return 8'hbe;
      8'h5b: return 8'h39;
      8'h5c: return 8'h4a;
      8'h5d: return 8'h4c;
      8'h5e: return 8'h58;
      8'h5f: return 8'hcf;
      8'h60: return 8'hd0;
      8'h61: return 8'hef;
      8'h62: return 8'haa;
      8'h63: return 8'hfb;
      8'h64: return 8'h43;
      8'h65: return 8'h4d;
      8'h66: return 8'h33;
      8'h67: return 8'h85;
      8'h68: return 8'h45;
      8'h69: return 8'hf9;
      8'h6a: return 8'h02;
      8'h6b: return 8'h7f;
      8'h6c: return 8'h50;
      8'h6d: return 8'h3c;
      8'h6e: return 8'h9f;
      8'h6f: return 8'ha8;
      8'h70: return 8'h51;
      8'h71: return 8'ha3;
      8'h72: return 8'h40;
      8'h73: return 8'h8f;
      8'h74: return 8'h92;
      8'h75: return 8'h9d;
      8'h76: return 8'h38;
      8'h77: return 8'hf5;
      8'h78: return 8'hbc;
      8'h79: return 8'hb6;
      8'h7a: return 8'hda;
      8'h7b: return 8'h21;
      8'h7c: return 8'h10;
      8'h7d: return 8'hff;
      8'h7e: return 8'hf3;
      8'h7f: return 8'hd2;
      8'h80: return 8'hcd;
      8'h81: return 8'h0c;
      8'h82: return 8'h13;
      8'h83: return 8'hec;
      8'h84: return 8'h5f;
      8'h85: return 8'h97;
      8'h86: return 8'h44;
      8'h87: return 8'h17;
      8'h88: return 8'hc4;
      8'h89: return 8'ha7;
      8'h8a: return 8'h7e;
      8'h8b: return 8'h3d;
      8'h8c: return 8'h64;
      8'h8d: return 8'h5d;
      8'h8e: return 8'h19;
      8'h8f: return 8'h73;
      8'h90: return 8'h60;
      8'h91: return 8'h81;
      8'h92: return 8'h4f;
      8'h93: return 8'hdc;
      8'h94: return 8'h22;
      8'h95: return 8'h2a;
      8'h96: return 8'h90;
      8'h97: return 8'h88;
      8'h98: return 8'h46;
      8'h99: return 8'hee;
      8'h9a: return 8'hb8;
      8'h9b: return 8'h14;
      8'h9c: return 8'hde;
      8'h9d: return 8'h5e;
      8'h9e: return 8'h0b;
      8'h9f: return 8'hdb;
      8'ha0: return 8'he0;
      8'ha1: return 8'h32;
      8'ha2: return 8'h3a;
      8'ha3: return 8'h0a;
      8'ha4: return 8'h49;
      8'ha5: return 8'h06;
      8'ha6: return 8'h24;
      8'ha7: return 8'h5c;
      8'ha8: return 8'hc2;
      8'ha9: return 8'hd3;
      8'haa: return 8'hac;
      8'hab: return 8'h62;
      8'hac: return 8'h91;
      8'had: return 8'h95;
      8'hae: return 8'he4;
      8'haf: return 8'h79;
      8'hb0: return 8'he7;
      8'hb1: return 8'hc8;
      8'hb2: return 8'h37;
      8'hb3: return 8'h6d;
      8'hb4: return 8'h8d;
      8'hb5: return 8'hd5;
      8'hb6: return 8'h4e;
      8'hb7: return 8'ha9;
      8'hb8: return 8'h6c;
      8'hb9: return 8'h56;
      8'hba: return 8'hf4;
      8'hbb: return 8'hea;
      8'hbc: return 8'h65;
      8'hbd: return 8'h7a;
      8'hbe: return 8'hae;
      8'hbf: return 8'h08;
      8'hc0: return 8'hba;
      8'hc1: return 8'h78;
      8'hc2: return 8'h25;
      8'hc3: return 8'h2e;
      8'hc4: return 8'h1c;
      8'hc5: return 8'ha6;
      8'hc6: return 8'hb4;
      8'hc7: return 8'hc6;
      8'hc8: return 8'he8;
      8'hc9: return 8'hdd;
      8'hca: return 8'h74;
      8'hcb: return 8'h1f;
      8'hcc: return 8'h4b;
      8'hcd: return 8'hbd;
      8'hce: return 8'h8b;
      8'hcf: return 8'h8a;
      8'hd0: return 8'h70;
      8'hd1: return 8'h3e;
      8'hd2: return 8'hb5;
      8'hd3: return 8'h66;
      8'hd4: return 8'h48;
      8'hd5: return 8'h03;
      8'hd6: return 8'hf6;
      8'hd7: return 8'h0e;
      8'hd8: return 8'h61;
      8'hd9: return 8'h35;
      8'hda: return 8'h57;
      8'hdb: return 8'hb9;
      8'hdc: return 8'h86;
      8'hdd: return 8'hc1;
      8'hde: return 8'h1d;
      8'hdf: return 8'h9e;
      8'he0: return 8'he1;
      8'he1: return 8'hf8;
      8'he2: return 8'h98;
      8'he3: return 8'h11;
      8'he4: return 8'h69;
      8'he5: return 8'hd9;
      8'he6: return 8'h8e;
      8'he7: return 8'h94;
      8'he8: return 8'h9b;
      8'he9: return 8'h1e;
      8'hea: return 8'h87;
      8'heb: return 8'he9;
      8'hec: return 8'hce;
      8'hed: return 8'h55;
      8'hee: return 8'h28;
      8'hef: return 8'hdf;
      8'hf0: return 8'h8c;
      8'hf1: return 8'ha1;
      8'hf2: return 8'h89;
      8'hf3: return 8'h0d;
      8'hf4: return 8'hbf;
      8'hf5: return 8'he6;
      8'hf6: return 8'h42;
      8'hf7: return 8'h68;
      8'hf8: return 8'h41;
      8'hf9: return 8'h99;
      8'hfa: return 8'h2d;
      8'hfb: return 8'h0f;
      8'hfc: return 8'hb0;
      8'hfd: return 8'h54;
      8'hfe: return 8'hbb;
      8'hff: return 8'h16;
    endcase
  endfunction

  task automatic aes128_expand_key(input byte_array_t key, output byte_array_t round_key);
    byte unsigned temp[0:3], rcon;
    int generated, i;
    round_key=new[176];
    for(i=0;i<16;i++) round_key[i]=key[i];
    generated=16; rcon=1;
    while(generated<176) begin
      for(i=0;i<4;i++) temp[i]=round_key[generated-4+i];
      if((generated%16)==0) begin
        {temp[0],temp[1],temp[2],temp[3]}={aes_sbox(temp[1])^rcon,aes_sbox(temp[2]),aes_sbox(temp[3]),aes_sbox(temp[0])};
        rcon=xtime8(rcon);
      end
      for(i=0;i<4;i++) begin round_key[generated]=round_key[generated-16]^temp[i]; generated++; end
    end
  endtask

  task automatic aes128_encrypt_block(input byte_array_t block, input byte_array_t round_key,
                                      output byte_array_t encrypted);
    byte unsigned s[0:15], t[0:15], a0,a1,a2,a3;
    int i,r,c;
    encrypted=new[16];
    for(i=0;i<16;i++) s[i]=block[i]^round_key[i];
    for(r=1;r<=10;r++) begin
      for(i=0;i<16;i++) t[i]=aes_sbox(s[i]);
      for(c=0;c<4;c++) begin
        s[4*c+0]=t[4*((c+0)%4)+0]; s[4*c+1]=t[4*((c+1)%4)+1];
        s[4*c+2]=t[4*((c+2)%4)+2]; s[4*c+3]=t[4*((c+3)%4)+3];
      end
      if(r<10) for(c=0;c<4;c++) begin
        a0=s[4*c];a1=s[4*c+1];a2=s[4*c+2];a3=s[4*c+3];
        t[4*c]=xtime8(a0)^(xtime8(a1)^a1)^a2^a3;
        t[4*c+1]=a0^xtime8(a1)^(xtime8(a2)^a2)^a3;
        t[4*c+2]=a0^a1^xtime8(a2)^(xtime8(a3)^a3);
        t[4*c+3]=(xtime8(a0)^a0)^a1^a2^xtime8(a3);
        s[4*c]=t[4*c];s[4*c+1]=t[4*c+1];s[4*c+2]=t[4*c+2];s[4*c+3]=t[4*c+3];
      end
      for(i=0;i<16;i++) s[i]^=round_key[16*r+i];
    end
    for(i=0;i<16;i++) encrypted[i]=s[i];
  endtask

  function automatic logic [127:0] aes128_encrypt_counter(input int value,
                                                           input byte_array_t round_key);
    byte unsigned s[0:15], t[0:15], a0,a1,a2,a3,plain;
    logic [127:0] result;
    int i,r,c;
    for(i=0;i<16;i++)begin
      case(i) 12:plain=byte'(value>>24);13:plain=byte'(value>>16);
              14:plain=byte'(value>>8);15:plain=byte'(value);default:plain=0;endcase
      s[i]=plain^round_key[i];
    end
    for(r=1;r<=10;r++)begin
      for(i=0;i<16;i++)t[i]=aes_sbox(s[i]);
      for(c=0;c<4;c++)begin
        s[4*c]=t[4*((c+0)%4)];s[4*c+1]=t[4*((c+1)%4)+1];
        s[4*c+2]=t[4*((c+2)%4)+2];s[4*c+3]=t[4*((c+3)%4)+3];
      end
      if(r<10)for(c=0;c<4;c++)begin
        a0=s[4*c];a1=s[4*c+1];a2=s[4*c+2];a3=s[4*c+3];
        t[4*c]=xtime8(a0)^(xtime8(a1)^a1)^a2^a3;
        t[4*c+1]=a0^xtime8(a1)^(xtime8(a2)^a2)^a3;
        t[4*c+2]=a0^a1^xtime8(a2)^(xtime8(a3)^a3);
        t[4*c+3]=(xtime8(a0)^a0)^a1^a2^xtime8(a3);
        s[4*c]=t[4*c];s[4*c+1]=t[4*c+1];s[4*c+2]=t[4*c+2];s[4*c+3]=t[4*c+3];
      end
      for(i=0;i<16;i++)s[i]^=round_key[16*r+i];
    end
    result='0;for(i=0;i<16;i++)result[8*i+:8]=s[i];return result;
  endfunction

  task automatic aes128_ctr(input byte_array_t key, input int out_len,
                            output byte_array_t stream);
    byte_array_t round_key;
    logic [127:0] encrypted_counter;
    int pos, i, value;
    aes128_expand_key(key,round_key);
    stream=new[out_len];
    pos=0; value=0;
    while(pos<out_len) begin
      encrypted_counter=aes128_encrypt_counter(value,round_key);
      for(i=0;i<16 && pos+i<out_len;i++)stream[pos+i]=encrypted_counter[8*i+:8];
      pos+=16; value++;
    end
  endtask

  function automatic logic [3:0] gf16_mul(input logic [3:0] a,input logic [3:0] b);
    case ({a,b})
      8'h00:return 4'h0; 8'h01:return 4'h0; 8'h02:return 4'h0; 8'h03:return 4'h0; 8'h04:return 4'h0; 8'h05:return 4'h0; 8'h06:return 4'h0; 8'h07:return 4'h0; 8'h08:return 4'h0; 8'h09:return 4'h0; 8'h0a:return 4'h0; 8'h0b:return 4'h0; 8'h0c:return 4'h0; 8'h0d:return 4'h0; 8'h0e:return 4'h0; 8'h0f:return 4'h0;
      8'h10:return 4'h0; 8'h11:return 4'h1; 8'h12:return 4'h2; 8'h13:return 4'h3; 8'h14:return 4'h4; 8'h15:return 4'h5; 8'h16:return 4'h6; 8'h17:return 4'h7; 8'h18:return 4'h8; 8'h19:return 4'h9; 8'h1a:return 4'ha; 8'h1b:return 4'hb; 8'h1c:return 4'hc; 8'h1d:return 4'hd; 8'h1e:return 4'he; 8'h1f:return 4'hf;
      8'h20:return 4'h0; 8'h21:return 4'h2; 8'h22:return 4'h4; 8'h23:return 4'h6; 8'h24:return 4'h8; 8'h25:return 4'ha; 8'h26:return 4'hc; 8'h27:return 4'he; 8'h28:return 4'h3; 8'h29:return 4'h1; 8'h2a:return 4'h7; 8'h2b:return 4'h5; 8'h2c:return 4'hb; 8'h2d:return 4'h9; 8'h2e:return 4'hf; 8'h2f:return 4'hd;
      8'h30:return 4'h0; 8'h31:return 4'h3; 8'h32:return 4'h6; 8'h33:return 4'h5; 8'h34:return 4'hc; 8'h35:return 4'hf; 8'h36:return 4'ha; 8'h37:return 4'h9; 8'h38:return 4'hb; 8'h39:return 4'h8; 8'h3a:return 4'hd; 8'h3b:return 4'he; 8'h3c:return 4'h7; 8'h3d:return 4'h4; 8'h3e:return 4'h1; 8'h3f:return 4'h2;
      8'h40:return 4'h0; 8'h41:return 4'h4; 8'h42:return 4'h8; 8'h43:return 4'hc; 8'h44:return 4'h3; 8'h45:return 4'h7; 8'h46:return 4'hb; 8'h47:return 4'hf; 8'h48:return 4'h6; 8'h49:return 4'h2; 8'h4a:return 4'he; 8'h4b:return 4'ha; 8'h4c:return 4'h5; 8'h4d:return 4'h1; 8'h4e:return 4'hd; 8'h4f:return 4'h9;
      8'h50:return 4'h0; 8'h51:return 4'h5; 8'h52:return 4'ha; 8'h53:return 4'hf; 8'h54:return 4'h7; 8'h55:return 4'h2; 8'h56:return 4'hd; 8'h57:return 4'h8; 8'h58:return 4'he; 8'h59:return 4'hb; 8'h5a:return 4'h4; 8'h5b:return 4'h1; 8'h5c:return 4'h9; 8'h5d:return 4'hc; 8'h5e:return 4'h3; 8'h5f:return 4'h6;
      8'h60:return 4'h0; 8'h61:return 4'h6; 8'h62:return 4'hc; 8'h63:return 4'ha; 8'h64:return 4'hb; 8'h65:return 4'hd; 8'h66:return 4'h7; 8'h67:return 4'h1; 8'h68:return 4'h5; 8'h69:return 4'h3; 8'h6a:return 4'h9; 8'h6b:return 4'hf; 8'h6c:return 4'he; 8'h6d:return 4'h8; 8'h6e:return 4'h2; 8'h6f:return 4'h4;
      8'h70:return 4'h0; 8'h71:return 4'h7; 8'h72:return 4'he; 8'h73:return 4'h9; 8'h74:return 4'hf; 8'h75:return 4'h8; 8'h76:return 4'h1; 8'h77:return 4'h6; 8'h78:return 4'hd; 8'h79:return 4'ha; 8'h7a:return 4'h3; 8'h7b:return 4'h4; 8'h7c:return 4'h2; 8'h7d:return 4'h5; 8'h7e:return 4'hc; 8'h7f:return 4'hb;
      8'h80:return 4'h0; 8'h81:return 4'h8; 8'h82:return 4'h3; 8'h83:return 4'hb; 8'h84:return 4'h6; 8'h85:return 4'he; 8'h86:return 4'h5; 8'h87:return 4'hd; 8'h88:return 4'hc; 8'h89:return 4'h4; 8'h8a:return 4'hf; 8'h8b:return 4'h7; 8'h8c:return 4'ha; 8'h8d:return 4'h2; 8'h8e:return 4'h9; 8'h8f:return 4'h1;
      8'h90:return 4'h0; 8'h91:return 4'h9; 8'h92:return 4'h1; 8'h93:return 4'h8; 8'h94:return 4'h2; 8'h95:return 4'hb; 8'h96:return 4'h3; 8'h97:return 4'ha; 8'h98:return 4'h4; 8'h99:return 4'hd; 8'h9a:return 4'h5; 8'h9b:return 4'hc; 8'h9c:return 4'h6; 8'h9d:return 4'hf; 8'h9e:return 4'h7; 8'h9f:return 4'he;
      8'ha0:return 4'h0; 8'ha1:return 4'ha; 8'ha2:return 4'h7; 8'ha3:return 4'hd; 8'ha4:return 4'he; 8'ha5:return 4'h4; 8'ha6:return 4'h9; 8'ha7:return 4'h3; 8'ha8:return 4'hf; 8'ha9:return 4'h5; 8'haa:return 4'h8; 8'hab:return 4'h2; 8'hac:return 4'h1; 8'had:return 4'hb; 8'hae:return 4'h6; 8'haf:return 4'hc;
      8'hb0:return 4'h0; 8'hb1:return 4'hb; 8'hb2:return 4'h5; 8'hb3:return 4'he; 8'hb4:return 4'ha; 8'hb5:return 4'h1; 8'hb6:return 4'hf; 8'hb7:return 4'h4; 8'hb8:return 4'h7; 8'hb9:return 4'hc; 8'hba:return 4'h2; 8'hbb:return 4'h9; 8'hbc:return 4'hd; 8'hbd:return 4'h6; 8'hbe:return 4'h8; 8'hbf:return 4'h3;
      8'hc0:return 4'h0; 8'hc1:return 4'hc; 8'hc2:return 4'hb; 8'hc3:return 4'h7; 8'hc4:return 4'h5; 8'hc5:return 4'h9; 8'hc6:return 4'he; 8'hc7:return 4'h2; 8'hc8:return 4'ha; 8'hc9:return 4'h6; 8'hca:return 4'h1; 8'hcb:return 4'hd; 8'hcc:return 4'hf; 8'hcd:return 4'h3; 8'hce:return 4'h4; 8'hcf:return 4'h8;
      8'hd0:return 4'h0; 8'hd1:return 4'hd; 8'hd2:return 4'h9; 8'hd3:return 4'h4; 8'hd4:return 4'h1; 8'hd5:return 4'hc; 8'hd6:return 4'h8; 8'hd7:return 4'h5; 8'hd8:return 4'h2; 8'hd9:return 4'hf; 8'hda:return 4'hb; 8'hdb:return 4'h6; 8'hdc:return 4'h3; 8'hdd:return 4'he; 8'hde:return 4'ha; 8'hdf:return 4'h7;
      8'he0:return 4'h0; 8'he1:return 4'he; 8'he2:return 4'hf; 8'he3:return 4'h1; 8'he4:return 4'hd; 8'he5:return 4'h3; 8'he6:return 4'h2; 8'he7:return 4'hc; 8'he8:return 4'h9; 8'he9:return 4'h7; 8'hea:return 4'h6; 8'heb:return 4'h8; 8'hec:return 4'h4; 8'hed:return 4'ha; 8'hee:return 4'hb; 8'hef:return 4'h5;
      8'hf0:return 4'h0; 8'hf1:return 4'hf; 8'hf2:return 4'hd; 8'hf3:return 4'h2; 8'hf4:return 4'h9; 8'hf5:return 4'h6; 8'hf6:return 4'h4; 8'hf7:return 4'hb; 8'hf8:return 4'h1; 8'hf9:return 4'he; 8'hfa:return 4'hc; 8'hfb:return 4'h3; 8'hfc:return 4'h8; 8'hfd:return 4'h7; 8'hfe:return 4'h5; 8'hff:return 4'ha;
    endcase
  endfunction
  function automatic logic [3:0] gf16_inv(input logic [3:0] a);
    logic [3:0] a2,a4,a8;
    a2=gf16_mul(a,a);a4=gf16_mul(a2,a2);a8=gf16_mul(a4,a4);
    return gf16_mul(a8,gf16_mul(a2,a4));
  endfunction
endpackage

