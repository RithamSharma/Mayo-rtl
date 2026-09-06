`timescale 1ns/1ps
module tb_round1_native_param;
  import mayo_params_pkg::*;
  import mayo_crypto_pkg::*;
  import mayo_native_pkg::*;

  byte_array_t seed, randomizer, message, pk, sk, signature, opened, signed_message;
  bit ok, valid;
  int parameter_set, i, file_handle, ch;
  string filename;

  task automatic compare_file(input byte_array_t actual, input string path);
    file_handle = $fopen(path, "rb");
    if (!file_handle) $fatal(1, "cannot open %s", path);
    for (i = 0; i < actual.size(); i++) begin
      ch = $fgetc(file_handle);
      if (ch < 0 || actual[i] !== byte'(ch))
        $fatal(1, "MAYO-%0d mismatch in %s byte %0d", parameter_set, path, i);
    end
    if ($fgetc(file_handle) >= 0) $fatal(1, "%s has trailing data", path);
    $fclose(file_handle);
  endtask

  initial begin
    if (!$value$plusargs("P=%d", parameter_set)) parameter_set = 1;
    if (!(parameter_set==1 || parameter_set==2 || parameter_set==3 || parameter_set==5))
      $fatal(1, "invalid Round-1 parameter set %0d", parameter_set);

    message = new[3]; message[0]="a"; message[1]="b"; message[2]="c";
    seed = new[mayo_sk_bytes(parameter_set)];
    randomizer = new[mayo_salt_bytes(parameter_set)];
    for (i=0; i<seed.size(); i++) seed[i]=byte'(i);
    for (i=0; i<randomizer.size(); i++) randomizer[i]=byte'(i);

    mayo_keypair_from_seed(parameter_set, seed, pk, sk, ok);
    if (!ok) $fatal(1, "MAYO-%0d key generation failed", parameter_set);
    filename=$sformatf("vectors/round1_ref_pk%0d.bin", parameter_set);
    compare_file(pk, filename);

    mayo_sign_with_randomizer(parameter_set, message, sk, randomizer, signature, ok);
    if (!ok) $fatal(1, "MAYO-%0d signing failed", parameter_set);
    filename=$sformatf("vectors/round1_ref_sig%0d.bin", parameter_set);
    compare_file(signature, filename);

    mayo_verify(parameter_set, message, signature, pk, valid);
    if (!valid) $fatal(1, "MAYO-%0d self-generated signature rejected", parameter_set);
    signature[0] ^= 1;
    mayo_verify(parameter_set, message, signature, pk, valid);
    if (valid) $fatal(1, "MAYO-%0d accepted corrupted signature", parameter_set);
    signature[0] ^= 1;

    signed_message=new[signature.size()+message.size()];
    for(i=0;i<signature.size();i++)signed_message[i]=signature[i];
    for(i=0;i<message.size();i++)signed_message[signature.size()+i]=message[i];
    mayo_open(parameter_set, signed_message, pk, opened, valid);
    if (!valid || opened.size()!=message.size()) $fatal(1, "MAYO-%0d open failed", parameter_set);
    for (i=0; i<message.size(); i++) if (opened[i]!==message[i])
      $fatal(1, "MAYO-%0d opened message mismatch", parameter_set);

    $display("ROUND1 MAYO-%0d KEYGEN/SIGN/VERIFY/OPEN PASS", parameter_set);
    $finish;
  end
endmodule
