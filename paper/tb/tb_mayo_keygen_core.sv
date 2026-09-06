`timescale 1ns/1ps

module tb_mayo_keygen_core;
  logic clk=0;
  logic rst_n=0;
  always #5 clk=~clk;
  logic start;
  logic [191:0] seed_sk;
  logic out_valid;
  logic [7:0] out_byte;
  logic busy;
  logic done;
  reg [7:0] sk_bytes[0:23];
  reg [7:0] expected_pk[0:1167];
  integer i;
  integer output_index;

  mayo_keygen_core dut(
    .clk_i(clk),.rst_ni(rst_n),.start_i(start),.seed_sk_i(seed_sk),
    .out_valid_o(out_valid),.out_ready_i(1'b1),.out_byte_o(out_byte),
    .busy_o(busy),.done_o(done)
  );

  initial begin
    $readmemh("vectors/generated/mayo1_kat0_sk.hex",sk_bytes);
    $readmemh("vectors/generated/mayo1_kat0_pk.hex",expected_pk);
    start=0;seed_sk=0;
    for(i=0;i<24;i=i+1) seed_sk[8*i +:8]=sk_bytes[i];
    repeat(3) @(posedge clk);rst_n=1;
    output_index=0;
    @(negedge clk);start=1;
    @(negedge clk);start=0;
    while(!done) begin
      @(posedge clk);
      if(out_valid) begin
        if(out_byte!==expected_pk[output_index])
          $fatal(1,"MAYO1 KeyGen KAT mismatch at byte %0d: got %02x expected %02x",
                 output_index,out_byte,expected_pk[output_index]);
        output_index=output_index+1;
      end
    end
    if(output_index!=1168)$fatal(1,"MAYO1 compact PK length mismatch: %0d",output_index);
    $display("PASS: complete MAYO1 CompactKeyGen matches NIST Round-1 KAT");
    $finish;
  end
endmodule
