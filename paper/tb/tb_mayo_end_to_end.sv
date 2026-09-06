`timescale 1ns/1ps

// One transaction-level proof spanning the three complete paper-profile cores:
// seed -> CompactKeyGen -> compact public key, message/seed/randomizer -> Sign,
// then generated public key/message/signature -> Verify. A corrupted signature
// must be rejected by the same verifier instance.
module tb_mayo_end_to_end;
  logic clk=0,rst_n=0;
  always #5 clk=~clk;

  reg [7:0] sk[0:23],rnd[0:23],msg[0:32];
  reg [7:0] generated_pk[0:1167],generated_sig[0:320];
  integer i,pk_count,sig_count;

  logic kg_start,kg_valid,kg_busy,kg_done;
  logic [191:0] kg_seed;
  logic [7:0] kg_byte;

  logic s_msg_we,s_sk_we,s_rnd_we,s_start,s_valid,s_busy,s_done,s_success;
  logic [9:0] s_msg_addr;
  logic [4:0] s_sk_addr,s_rnd_addr;
  logic [7:0] s_msg_byte,s_sk_byte,s_rnd_byte,s_byte;

  logic v_msg_we,v_pk_we,v_sig_we,v_start,v_busy,v_done,v_valid;
  logic [9:0] v_msg_addr;
  logic [10:0] v_pk_addr;
  logic [8:0] v_sig_addr;
  logic [7:0] v_msg_byte,v_pk_byte,v_sig_byte;

  mayo_keygen_core u_keygen(
    .clk_i(clk),.rst_ni(rst_n),.start_i(kg_start),.seed_sk_i(kg_seed),
    .out_valid_o(kg_valid),.out_ready_i(1'b1),.out_byte_o(kg_byte),
    .busy_o(kg_busy),.done_o(kg_done));

  mayo_sign_core u_sign(
    .clk_i(clk),.rst_ni(rst_n),
    .message_we_i(s_msg_we),.message_addr_i(s_msg_addr),.message_byte_i(s_msg_byte),
    .secret_key_we_i(s_sk_we),.secret_key_addr_i(s_sk_addr),.secret_key_byte_i(s_sk_byte),
    .randomizer_we_i(s_rnd_we),.randomizer_addr_i(s_rnd_addr),.randomizer_byte_i(s_rnd_byte),
    .start_i(s_start),.message_bytes_i(11'd33),
    .out_valid_o(s_valid),.out_ready_i(1'b1),.out_byte_o(s_byte),
    .busy_o(s_busy),.done_o(s_done),.success_o(s_success));

  mayo_verify_core u_verify(
    .clk_i(clk),.rst_ni(rst_n),
    .message_we_i(v_msg_we),.message_addr_i(v_msg_addr),.message_byte_i(v_msg_byte),
    .public_key_we_i(v_pk_we),.public_key_addr_i(v_pk_addr),.public_key_byte_i(v_pk_byte),
    .signature_we_i(v_sig_we),.signature_addr_i(v_sig_addr),.signature_byte_i(v_sig_byte),
    .start_i(v_start),.message_bytes_i(11'd33),
    .busy_o(v_busy),.done_o(v_done),.valid_o(v_valid));

  task automatic run_verify(input logic expect_valid);
    begin
      for(i=0;i<33;i=i+1)begin
        @(negedge clk);v_msg_we=1;v_msg_addr=i;v_msg_byte=msg[i];
      end
      @(negedge clk);v_msg_we=0;
      for(i=0;i<1168;i=i+1)begin
        @(negedge clk);v_pk_we=1;v_pk_addr=i;v_pk_byte=generated_pk[i];
      end
      @(negedge clk);v_pk_we=0;
      for(i=0;i<321;i=i+1)begin
        @(negedge clk);v_sig_we=1;v_sig_addr=i;v_sig_byte=generated_sig[i];
      end
      @(negedge clk);v_sig_we=0;v_start=1;
      @(negedge clk);v_start=0;
      wait(v_done);
      if(v_valid!==expect_valid)
        $fatal(1,"end-to-end Verify result %0d expected %0d",v_valid,expect_valid);
    end
  endtask

  initial begin
    $readmemh("vectors/generated/mayo1_kat0_sk.hex",sk);
    $readmemh("vectors/generated/mayo1_kat0_randomizer.hex",rnd);
    $readmemh("vectors/generated/mayo1_kat0_msg.hex",msg);
    kg_start=0;kg_seed=0;
    s_msg_we=0;s_sk_we=0;s_rnd_we=0;s_start=0;
    v_msg_we=0;v_pk_we=0;v_sig_we=0;v_start=0;
    s_msg_addr=0;s_sk_addr=0;s_rnd_addr=0;
    v_msg_addr=0;v_pk_addr=0;v_sig_addr=0;
    for(i=0;i<24;i=i+1)kg_seed[8*i+:8]=sk[i];
    repeat(3)@(posedge clk);rst_n=1;

    pk_count=0;
    @(negedge clk);kg_start=1;
    @(negedge clk);kg_start=0;
    while(!kg_done)begin
      @(posedge clk);
      if(kg_valid)begin generated_pk[pk_count]=kg_byte;pk_count=pk_count+1;end
    end
    if(pk_count!=1168)$fatal(1,"generated public-key length %0d",pk_count);

    for(i=0;i<33;i=i+1)begin
      @(negedge clk);s_msg_we=1;s_msg_addr=i;s_msg_byte=msg[i];
    end
    @(negedge clk);s_msg_we=0;
    for(i=0;i<24;i=i+1)begin
      @(negedge clk);s_sk_we=1;s_sk_addr=i;s_sk_byte=sk[i];
      s_rnd_we=1;s_rnd_addr=i;s_rnd_byte=rnd[i];
    end
    @(negedge clk);s_sk_we=0;s_rnd_we=0;s_start=1;
    @(negedge clk);s_start=0;sig_count=0;
    while(!s_done)begin
      @(posedge clk);
      if(s_valid)begin generated_sig[sig_count]=s_byte;sig_count=sig_count+1;end
    end
    if(!s_success||sig_count!=321)
      $fatal(1,"generated signature failed or length %0d",sig_count);

    run_verify(1'b1);
    generated_sig[0]=generated_sig[0]^8'h01;
    run_verify(1'b0);
    $display("PASS: end-to-end CompactKeyGen -> Sign -> Verify and tamper rejection");
    $finish;
  end
endmodule
