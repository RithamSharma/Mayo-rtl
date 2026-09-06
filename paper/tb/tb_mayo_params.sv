module tb_mayo_params;
  import mayo_params_pkg::*;

  logic [PACKED_W-1:0] sample_word;

  initial begin
    if (FIELD_SIZE != 16 || N != 66 || M != 64 || O != 8 || K != 9) begin
      $fatal(1, "PAPER_2024 MAYO1 base parameters are incorrect");
    end
    if (V != 58 || PACKED_W != 256 || AUGMENTED_W != 292) begin
      $fatal(1, "PAPER_2024 MAYO1 derived widths are incorrect");
    end
    if (AES_LANES != 2 || VECTOR_ALUS != 9 || MEMORY_BANKS != 10) begin
      $fatal(1, "PAPER_2024 MAYO1 architecture constants are incorrect");
    end

    sample_word = '0;
    sample_word[3:0] = 4'ha;
    sample_word[255:252] = 4'h5;
    #1;
    if (packed_element(sample_word, 0) != 4'ha ||
        packed_element(sample_word, 63) != 4'h5) begin
      $fatal(1, "packed nibble order is incorrect");
    end
    $display("PASS: PAPER_2024 MAYO1 parameters and nibble order");
    $finish;
  end
endmodule
