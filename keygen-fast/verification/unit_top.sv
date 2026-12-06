// Simulation-only wrapper for actual cryptographic RTL blocks; no synthesis.
module unit_top(input wire clk,rst,start,clear,
    input wire [3:0] a,b,c, output wire [3:0] mul,y0,y1,y2,y3,
    input wire [127:0] key,block_in,output wire [127:0] block_out,
    output wire key_ready, input wire in_valid,out_ready,
    output wire in_ready,aes_done,
    input wire [13:0] tag, output wire [13:0] out_tag,
    output wire [1407:0] keys,
    input wire [191:0] seed,output wire [1983:0] expanded,
    output wire hash_done,input wire [255:0] planes,output wire [255:0] nibbles,roundtrip);
    wire hb;
    gf16_mul m(.a(a),.b(b),.y(mul));
    gf16_vector_mac #(.LANES(1),.SHARED(0),.FUSED(0)) m0(a,b,c,y0);
    gf16_vector_mac #(.LANES(1),.SHARED(1),.FUSED(0)) m1(a,b,c,y1);
    gf16_vector_mac #(.LANES(1),.SHARED(0),.FUSED(1)) m2(a,b,c,y2);
    gf16_vector_mac #(.LANES(1),.SHARED(1),.FUSED(1)) m3(a,b,c,y3);
    aes_key_expand exp0(.clk(clk),.rst(rst),.clear(clear),.start(start),.key(key),.valid(key_ready),.keys(keys));
    aes_block_engine #(.PIPELINED(1)) aes(.clk(clk),.rst(rst),.clear(clear),.keys(keys),
      .in_valid(in_valid&&key_ready),.in_ready(in_ready),.in_block(block_in),.in_tag(tag),
      .out_valid(aes_done),.out_ready(out_ready),.out_block(block_out),.out_tag(out_tag));
    shake256_seed hash(.clk(clk),.rst(rst),.start(start),.clear(clear),.seed(seed),.busy(hb),.done(hash_done),.expanded(expanded));
    bitslice_decode dec(planes,nibbles);
    bitslice_encode enc(nibbles,roundtrip);
endmodule
