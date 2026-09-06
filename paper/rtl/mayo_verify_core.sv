`timescale 1ns/1ps

// Complete PAPER_2024 MAYO1 detached-signature verifier. Message, compact
// public key, and signature bytes are loaded through simple write ports before
// start_i. The implementation uses the shared 64-lane GF(16) vector shape.
module mayo_verify_core #(
  parameter int unsigned MAX_MESSAGE_BYTES = 1024,
  parameter int unsigned MSG_ADDR_W = $clog2(MAX_MESSAGE_BYTES)
) (
  input  logic                  clk_i,
  input  logic                  rst_ni,
  input  logic                  message_we_i,
  input  logic [MSG_ADDR_W-1:0] message_addr_i,
  input  logic [7:0]            message_byte_i,
  input  logic                  public_key_we_i,
  input  logic [10:0]           public_key_addr_i,
  input  logic [7:0]            public_key_byte_i,
  input  logic                  signature_we_i,
  input  logic [8:0]            signature_addr_i,
  input  logic [7:0]            signature_byte_i,
  input  logic                  start_i,
  input  logic [MSG_ADDR_W:0]   message_bytes_i,
  output logic                  busy_o,
  output logic                  done_o,
  output logic                  valid_o
);
  localparam integer N=66, V=58, O=8, K=9;
  localparam integer P1_VECTORS=V*(V+1)/2;
  localparam integer P2_VECTORS=V*O;
  localparam integer P3_VECTORS=O*(O+1)/2;
  localparam integer PUBLIC_VECTORS=P1_VECTORS+P2_VECTORS+P3_VECTORS;
  localparam integer AES_VECTORS=P1_VECTORS+P2_VECTORS;
  localparam integer AES_BYTES=AES_VECTORS*32;

  typedef enum logic [4:0] {
    S_IDLE,S_LOAD_SEED,S_LOAD_P3,S_AES_START,S_AES_OUTPUT,
    S_HASH_MSG_START,S_HASH_MSG_FEED,S_HASH_MSG_OUTPUT,
    S_HASH_TARGET_START,S_HASH_TARGET_FEED,S_HASH_TARGET_OUTPUT,
    S_DECODE_SIG,S_INIT_PS,S_P1,S_P2,S_P3,S_INIT_SPS,S_SPS,S_WHIP,S_FINISH
  } state_e;
  state_e control_q;

  (* ram_style="block" *) logic [7:0] message_mem[0:MAX_MESSAGE_BYTES-1];
  (* ram_style="block" *) logic [7:0] pk_mem[0:1167];
  (* ram_style="block" *) logic [7:0] sig_mem[0:320];
  logic [7:0] digest[0:31];
  logic [3:0] signature_vector[0:K*N-1];
  logic public_we,ps_we,sps_we;
  logic [11:0] public_wr_addr,public_rd_addr;
  logic [9:0] ps_wr_addr,ps_rd_addr;
  logic [6:0] sps_wr_addr,sps_rd_addr_a,sps_rd_addr_b;
  logic [255:0] public_wr_data,public_rd_data,ps_wr_data,ps_rd_data;
  logic [255:0] sps_wr_data,sps_rd_data_a,sps_rd_data_b;
  logic [127:0] seed_pk_q;
  logic [255:0] raw_group_q;
  logic [255:0] target_q;
  logic [255:0] whip_q;
  integer message_bytes_q;
  integer index_q;
  integer group_byte_q;
  integer vector_index_q;
  integer r_q,c_q,j_q,i_q;
  integer mem_p_index;
  logic memory_phase_q;

  logic shake_start,shake_in_valid,shake_in_ready;
  logic [7:0] shake_in_byte;
  logic shake_out_valid,shake_out_ready;
  logic [7:0] shake_out_byte;
  logic shake_busy,shake_done;
  logic aes_start,aes_out_valid,aes_out_ready;
  logic [7:0] aes_out_byte;
  logic aes_busy,aes_done;

  mayo_vector_ram #(.DEPTH(PUBLIC_VECTORS),.ADDR_W(12)) u_public_ram(
    .clk_i,.we_i(public_we),.wr_addr_i(public_wr_addr),.wr_data_i(public_wr_data),
    .rd_addr_i(public_rd_addr),.rd_data_o(public_rd_data));
  mayo_vector_ram #(.DEPTH(N*K),.ADDR_W(10)) u_ps_ram(
    .clk_i,.we_i(ps_we),.wr_addr_i(ps_wr_addr),.wr_data_i(ps_wr_data),
    .rd_addr_i(ps_rd_addr),.rd_data_o(ps_rd_data));
  mayo_vector_ram_2r #(.DEPTH(K*K),.ADDR_W(7)) u_sps_ram(
    .clk_i,.we_i(sps_we),.wr_addr_i(sps_wr_addr),.wr_data_i(sps_wr_data),
    .rd_addr_a_i(sps_rd_addr_a),.rd_data_a_o(sps_rd_data_a),
    .rd_addr_b_i(sps_rd_addr_b),.rd_data_b_o(sps_rd_data_b));

  function automatic logic [3:0] gf_mul(input logic [3:0] a,input logic [3:0] b);
    logic [7:0] p;integer bit_i;
    begin
      p=0;for(bit_i=0;bit_i<4;bit_i=bit_i+1)if(b[bit_i])p=p^({4'b0,a}<<bit_i);
      for(bit_i=7;bit_i>=4;bit_i=bit_i-1)if(p[bit_i])begin
        p[bit_i]=0;p[bit_i-3]=p[bit_i-3]^1'b1;p[bit_i-4]=p[bit_i-4]^1'b1;
      end
      gf_mul=p[3:0];
    end
  endfunction

  function automatic logic [255:0] vector_scale(input logic [255:0] vector,input logic [3:0] scalar);
    logic [255:0] result;integer lane_i;
    begin
      for(lane_i=0;lane_i<64;lane_i=lane_i+1)
        result[4*lane_i+:4]=gf_mul(vector[4*lane_i+:4],scalar);
      vector_scale=result;
    end
  endfunction

  function automatic logic [255:0] decode_bitsliced(input logic [255:0] raw);
    logic [255:0] result;integer e,p,l,b;
    begin
      result='0;
      for(e=0;e<64;e=e+1)begin l=e/32;b=e%32;
        for(p=0;p<4;p=p+1)result[4*e+p]=raw[32*(2*p+l)+b];
      end
      decode_bitsliced=result;
    end
  endfunction

  function automatic integer triangular_index(input integer size,input integer row,input integer col);
    begin triangular_index=row*size-(row*(row-1))/2+(col-row);end
  endfunction

  function automatic logic [255:0] emulsify_once(input logic [255:0] value);
    logic [255:0] result;logic [3:0] top;integer e;
    begin
      result='0;top=value[255:252];
      for(e=1;e<64;e=e+1)result[4*e+:4]=value[4*(e-1)+:4];
      result[3:0]=gf_mul(top,8);result[11:8]=result[11:8]^gf_mul(top,2);
      result[15:12]=result[15:12]^gf_mul(top,8);
      emulsify_once=result;
    end
  endfunction

  always_comb begin : p_vector_memories
    logic [255:0] current_group;
    public_we=0;public_wr_addr=0;public_wr_data=0;public_rd_addr=0;
    ps_we=0;ps_wr_addr=0;ps_wr_data=0;ps_rd_addr=0;
    sps_we=0;sps_wr_addr=0;sps_wr_data=0;sps_rd_addr_a=0;sps_rd_addr_b=0;
    current_group=raw_group_q;
    mem_p_index=0;
    if(control_q==S_LOAD_P3)begin
      current_group[8*group_byte_q+:8]=pk_mem[16+vector_index_q*32+group_byte_q];
      if(group_byte_q==31)begin public_we=1;public_wr_addr=AES_VECTORS+vector_index_q;public_wr_data=decode_bitsliced(current_group);end
    end else if(control_q==S_AES_OUTPUT&&aes_out_valid&&aes_out_ready)begin
      current_group[8*group_byte_q+:8]=aes_out_byte;
      if(group_byte_q==31)begin public_we=1;public_wr_addr=vector_index_q;public_wr_data=decode_bitsliced(current_group);end
    end
    if(control_q==S_INIT_PS)begin ps_we=1;ps_wr_addr=index_q;ps_wr_data='0;end
    else if(control_q==S_P1)begin
      mem_p_index=triangular_index(V,r_q,c_q);public_rd_addr=mem_p_index;ps_rd_addr=r_q*K+j_q;
      if(memory_phase_q)begin ps_we=1;ps_wr_addr=r_q*K+j_q;ps_wr_data=ps_rd_data^vector_scale(public_rd_data,signature_vector[j_q*N+c_q]);end
    end else if(control_q==S_P2)begin
      public_rd_addr=P1_VECTORS+r_q*O+c_q;ps_rd_addr=r_q*K+j_q;
      if(memory_phase_q)begin ps_we=1;ps_wr_addr=r_q*K+j_q;ps_wr_data=ps_rd_data^vector_scale(public_rd_data,signature_vector[j_q*N+V+c_q]);end
    end else if(control_q==S_P3)begin
      mem_p_index=triangular_index(O,r_q,c_q);public_rd_addr=AES_VECTORS+mem_p_index;ps_rd_addr=(V+r_q)*K+j_q;
      if(memory_phase_q)begin ps_we=1;ps_wr_addr=(V+r_q)*K+j_q;ps_wr_data=ps_rd_data^vector_scale(public_rd_data,signature_vector[j_q*N+V+c_q]);end
    end
    if(control_q==S_INIT_SPS)begin sps_we=1;sps_wr_addr=index_q;sps_wr_data='0;end
    else if(control_q==S_SPS)begin
      ps_rd_addr=r_q*K+j_q;sps_rd_addr_a=i_q*K+j_q;
      if(memory_phase_q)begin sps_we=1;sps_wr_addr=i_q*K+j_q;sps_wr_data=sps_rd_data_a^vector_scale(ps_rd_data,signature_vector[i_q*N+r_q]);end
    end else if(control_q==S_WHIP)begin
      sps_rd_addr_a=i_q*K+j_q;sps_rd_addr_b=j_q*K+i_q;
    end
  end

  assign shake_start=(control_q==S_HASH_MSG_START)||(control_q==S_HASH_TARGET_START);
  assign shake_in_valid=(control_q==S_HASH_MSG_FEED)||(control_q==S_HASH_TARGET_FEED);
  always_comb begin
    if(control_q==S_HASH_MSG_FEED)shake_in_byte=message_mem[index_q];
    else if(index_q<32)shake_in_byte=digest[index_q];
    else shake_in_byte=sig_mem[297+index_q-32];
  end
  assign shake_out_ready=(control_q==S_HASH_MSG_OUTPUT)||(control_q==S_HASH_TARGET_OUTPUT);
  assign aes_start=(control_q==S_AES_START);
  assign aes_out_ready=(control_q==S_AES_OUTPUT);

  shake256_stream u_shake(
    .clk_i,.rst_ni,.start_i(shake_start),
    .message_bytes_i((control_q==S_HASH_MSG_START)?message_bytes_q:32'd56),
    .output_bytes_i(32'd32),.in_valid_i(shake_in_valid),.in_ready_o(shake_in_ready),
    .in_byte_i(shake_in_byte),.out_valid_o(shake_out_valid),
    .out_ready_i(shake_out_ready),.out_byte_o(shake_out_byte),
    .busy_o(shake_busy),.done_o(shake_done)
  );
  aes128_ctr_stream u_aes(
    .clk_i,.rst_ni,.start_i(aes_start),.key_i(seed_pk_q),.output_bytes_i(AES_BYTES),
    .out_valid_o(aes_out_valid),.out_ready_i(aes_out_ready),.out_byte_o(aes_out_byte),
    .busy_o(aes_busy),.done_o(aes_done)
  );

  always_ff @(posedge clk_i) begin : p_verify
    logic [255:0] next_group;
    logic [255:0] next_whip;
    integer p_index;
    if(!rst_ni)begin
      control_q<=S_IDLE;seed_pk_q<='0;raw_group_q<='0;target_q<='0;whip_q<='0;
      message_bytes_q<=0;index_q<=0;group_byte_q<=0;vector_index_q<=0;
      r_q<=0;c_q<=0;j_q<=0;i_q<=0;memory_phase_q<=0;busy_o<=0;done_o<=0;valid_o<=0;
    end else begin
      done_o<=1'b0;
      if(!busy_o)begin
        if(message_we_i&&message_addr_i<MAX_MESSAGE_BYTES)message_mem[message_addr_i]<=message_byte_i;
        if(public_key_we_i&&public_key_addr_i<1168)pk_mem[public_key_addr_i]<=public_key_byte_i;
        if(signature_we_i&&signature_addr_i<321)sig_mem[signature_addr_i]<=signature_byte_i;
      end
      case(control_q)
        S_IDLE:if(start_i)begin
          if(message_bytes_i>MAX_MESSAGE_BYTES)begin busy_o<=0;done_o<=1;valid_o<=0;end
          else begin message_bytes_q<=message_bytes_i;index_q<=0;valid_o<=0;busy_o<=1;
            control_q<=S_LOAD_SEED;end
        end
        S_LOAD_SEED:begin
          seed_pk_q[127-8*index_q-:8]<=pk_mem[index_q];
          if(index_q==15)begin index_q<=0;group_byte_q<=0;vector_index_q<=0;raw_group_q<='0;control_q<=S_LOAD_P3;end
          else index_q<=index_q+1;
        end
        S_LOAD_P3:begin
          next_group=raw_group_q;next_group[8*group_byte_q+:8]=pk_mem[16+vector_index_q*32+group_byte_q];
          raw_group_q<=next_group;
          if(group_byte_q==31)begin
            group_byte_q<=0;raw_group_q<='0;
            if(vector_index_q==P3_VECTORS-1)begin vector_index_q<=0;control_q<=S_AES_START;end
            else vector_index_q<=vector_index_q+1;
          end else group_byte_q<=group_byte_q+1;
        end
        S_AES_START:begin index_q<=0;group_byte_q<=0;vector_index_q<=0;raw_group_q<='0;control_q<=S_AES_OUTPUT;end
        S_AES_OUTPUT:if(aes_out_valid&&aes_out_ready)begin
          next_group=raw_group_q;next_group[8*group_byte_q+:8]=aes_out_byte;raw_group_q<=next_group;
          if(group_byte_q==31)begin
            group_byte_q<=0;raw_group_q<='0;
            if(vector_index_q==AES_VECTORS-1)begin index_q<=0;control_q<=S_HASH_MSG_START;end
            else vector_index_q<=vector_index_q+1;
          end else group_byte_q<=group_byte_q+1;
        end
        S_HASH_MSG_START:begin
          index_q<=0;
          if(message_bytes_q==0)control_q<=S_HASH_MSG_OUTPUT;
          else control_q<=S_HASH_MSG_FEED;
        end
        S_HASH_MSG_FEED:if(shake_in_valid&&shake_in_ready)begin
          if(index_q==message_bytes_q-1)begin index_q<=0;control_q<=S_HASH_MSG_OUTPUT;end else index_q<=index_q+1;
        end
        S_HASH_MSG_OUTPUT:if(shake_out_valid&&shake_out_ready)begin
          digest[index_q]<=shake_out_byte;
          if(index_q==31)begin index_q<=0;control_q<=S_HASH_TARGET_START;end else index_q<=index_q+1;
        end
        S_HASH_TARGET_START:begin index_q<=0;target_q<='0;control_q<=S_HASH_TARGET_FEED;end
        S_HASH_TARGET_FEED:if(shake_in_valid&&shake_in_ready)begin
          if(index_q==55)begin index_q<=0;control_q<=S_HASH_TARGET_OUTPUT;end else index_q<=index_q+1;
        end
        S_HASH_TARGET_OUTPUT:if(shake_out_valid&&shake_out_ready)begin
          target_q[8*index_q+:8]<=shake_out_byte;
          if(index_q==31)begin index_q<=0;control_q<=S_DECODE_SIG;end else index_q<=index_q+1;
        end
        S_DECODE_SIG:begin
          signature_vector[2*index_q]<=sig_mem[index_q][3:0];
          signature_vector[2*index_q+1]<=sig_mem[index_q][7:4];
          if(index_q==296)begin index_q<=0;control_q<=S_INIT_PS;end else index_q<=index_q+1;
        end
        S_INIT_PS:begin
          if(index_q==N*K-1)begin r_q<=0;c_q<=0;j_q<=0;memory_phase_q<=0;control_q<=S_P1;end else index_q<=index_q+1;
        end
        S_P1:begin
          if(!memory_phase_q)memory_phase_q<=1;else begin memory_phase_q<=0;
            if(j_q==K-1)begin j_q<=0;
              if(c_q==V-1)begin
                if(r_q==V-1)begin r_q<=0;c_q<=0;control_q<=S_P2;end
                else begin r_q<=r_q+1;c_q<=r_q+1;end
              end else c_q<=c_q+1;
            end else j_q<=j_q+1;
          end
        end
        S_P2:begin
          if(!memory_phase_q)memory_phase_q<=1;else begin memory_phase_q<=0;
            if(j_q==K-1)begin j_q<=0;
              if(c_q==O-1)begin c_q<=0;
                if(r_q==V-1)begin r_q<=0;c_q<=0;control_q<=S_P3;end else r_q<=r_q+1;
              end else c_q<=c_q+1;
            end else j_q<=j_q+1;
          end
        end
        S_P3:begin
          if(!memory_phase_q)memory_phase_q<=1;else begin memory_phase_q<=0;
            if(j_q==K-1)begin j_q<=0;
              if(c_q==O-1)begin
                if(r_q==O-1)begin index_q<=0;control_q<=S_INIT_SPS;end
                else begin r_q<=r_q+1;c_q<=r_q+1;end
              end else c_q<=c_q+1;
            end else j_q<=j_q+1;
          end
        end
        S_INIT_SPS:begin
          if(index_q==K*K-1)begin i_q<=0;j_q<=0;r_q<=0;memory_phase_q<=0;control_q<=S_SPS;end else index_q<=index_q+1;
        end
        S_SPS:begin
          if(!memory_phase_q)memory_phase_q<=1;else begin memory_phase_q<=0;
            if(r_q==N-1)begin r_q<=0;
              if(j_q==K-1)begin j_q<=0;
                if(i_q==K-1)begin i_q<=K-1;j_q<=K-1;whip_q<='0;control_q<=S_WHIP;end else i_q<=i_q+1;
              end else j_q<=j_q+1;
            end else r_q<=r_q+1;
          end
        end
        S_WHIP:begin
          if(!memory_phase_q)memory_phase_q<=1;else begin memory_phase_q<=0;
            next_whip=emulsify_once(whip_q)^sps_rd_data_a;
            if(i_q!=j_q)next_whip=next_whip^sps_rd_data_b;
            whip_q<=next_whip;
            if(j_q==K-1)begin
              if(i_q==0)begin valid_o<=(next_whip==target_q);control_q<=S_FINISH;end
              else begin i_q<=i_q-1;j_q<=i_q-1;end
            end else j_q<=j_q+1;
          end
        end
        S_FINISH:begin busy_o<=0;done_o<=1;control_q<=S_IDLE;end
        default:begin control_q<=S_IDLE;busy_o<=0;done_o<=1;valid_o<=0;end
      endcase
    end
  end
endmodule
