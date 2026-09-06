`timescale 1ns/1ps

// Convert the 32-byte bitsliced coefficient format used by the Round-1 keys
// to/from the project's 64-nibble packed vector format. Raw byte i occupies
// bitsliced_i[8*i +: 8], exactly as emitted by the AES-CTR byte stream.
module mayo_bitslice_decode (
  input  logic [255:0] bitsliced_i,
  output logic [255:0] packed_o
);
  integer element_i;
  integer plane_i;
  integer leg_i;
  integer bit_i;
  always_comb begin
    packed_o = '0;
    for (element_i = 0; element_i < 64; element_i = element_i + 1) begin
      leg_i = element_i / 32;
      bit_i = element_i % 32;
      for (plane_i = 0; plane_i < 4; plane_i = plane_i + 1)
        packed_o[4*element_i + plane_i] =
          bitsliced_i[32*(2*plane_i + leg_i) + bit_i];
    end
  end
endmodule

module mayo_bitslice_encode (
  input  logic [255:0] packed_i,
  output logic [255:0] bitsliced_o
);
  integer element_i;
  integer plane_i;
  integer leg_i;
  integer bit_i;
  always_comb begin
    bitsliced_o = '0;
    for (element_i = 0; element_i < 64; element_i = element_i + 1) begin
      leg_i = element_i / 32;
      bit_i = element_i % 32;
      for (plane_i = 0; plane_i < 4; plane_i = plane_i + 1)
        bitsliced_o[32*(2*plane_i + leg_i) + bit_i] =
          packed_i[4*element_i + plane_i];
    end
  end
endmodule
