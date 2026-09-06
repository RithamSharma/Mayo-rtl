`timescale 1ns/1ps

// Complete deterministic PAPER_2024 MAYO1 signing core. The external trusted
// random source supplies the 24-byte signing randomizer. The output is the
// detached 321-byte signature (297-byte encoded solution plus 24-byte salt).
module mayo_sign_core #(
  parameter int unsigned MAX_MESSAGE_BYTES=1024,
  parameter int unsigned MSG_ADDR_W=$clog2(MAX_MESSAGE_BYTES)
) (
  input logic clk_i,input logic rst_ni,
  input logic message_we_i,input logic [MSG_ADDR_W-1:0] message_addr_i,input logic [7:0] message_byte_i,
  input logic secret_key_we_i,input logic [4:0] secret_key_addr_i,input logic [7:0] secret_key_byte_i,
  input logic randomizer_we_i,input logic [4:0] randomizer_addr_i,input logic [7:0] randomizer_byte_i,
  input logic start_i,input logic [MSG_ADDR_W:0] message_bytes_i,
  output logic out_valid_o,input logic out_ready_i,output logic [7:0] out_byte_o,
  output logic busy_o,output logic done_o,output logic success_o
);
  localparam integer N=66,V=58,O=8,K=9,VARS=72;
  localparam integer P1V=V*(V+1)/2,P2V=V*O,AESV=P1V+P2V,AES_BYTES=AESV*32;
  typedef enum logic [5:0]{
    S_IDLE,S_EXP_START,S_EXP_FEED,S_EXP_OUT,S_AES_START,S_AES_OUT,
    S_INIT_L,S_COMPUTE_L,S_MSG_START,S_MSG_FEED,S_MSG_OUT,
    S_SALT_START,S_SALT_FEED,S_SALT_OUT,S_TARGET_START,S_TARGET_FEED,S_TARGET_OUT,
    S_V_START,S_V_FEED,S_V_OUT,S_INIT_VL,S_VL,S_INIT_PV,S_PV,S_INIT_VP,S_VP,
    S_WHIP,S_INIT_A,S_BUILD_A,S_LOAD_R,S_LOAD_MAT,S_LOAD_RHS,S_SOLVE_START,S_SOLVE_WAIT,
    S_COPY_SOLUTION,S_OUTPUT,S_FINISH
  }state_e;
  state_e control_q;

  logic [7:0] message_mem[0:MAX_MESSAGE_BYTES-1],secret_key[0:23],external_randomizer[0:23];
  logic [7:0] digest[0:31],salt[0:23];
  logic [3:0] oil[0:V*O-1],vinegar[0:K*V-1],solve_randomness[0:VARS-1],solution_q[0:VARS-1];
  logic public_we,l_we,vl_we,pv_we,vp_we,a_we;
  logic [11:0] public_wr_addr,public_rd_addr;
  logic [8:0] l_wr_addr,l_rd_addr;
  logic [6:0] vl_wr_addr,vl_rd_addr,vp_wr_addr,vp_rd_addr_a,vp_rd_addr_b,a_wr_addr,a_rd_addr;
  logic [9:0] pv_wr_addr,pv_rd_addr;
  logic [255:0] public_wr_data,public_rd_data,l_wr_data,l_rd_data;
  logic [255:0] vl_wr_data,vl_rd_data,pv_wr_data,pv_rd_data;
  logic [255:0] vp_wr_data,vp_rd_data_a,vp_rd_data_b,a_wr_data,a_rd_data;
  logic [127:0] seed_pk_q;logic [255:0] raw_group_q,target_q,y_q,whip_q;
  integer message_bytes_q,index_q,group_byte_q,vector_index_q,r_q,c_q,j_q,i_q;
  integer pair_shift_q,attempt_q,output_index_q;logic [3:0] row_acc_q;
  logic [1:0] memory_phase_q;

  logic shake_start,shake_in_valid,shake_in_ready,shake_out_valid,shake_out_ready,shake_busy,shake_done;
  logic [7:0] shake_in_byte,shake_out_byte;logic [31:0] shake_message_bytes,shake_output_bytes;
  logic aes_start,aes_out_valid,aes_out_ready,aes_busy,aes_done;logic [7:0] aes_out_byte;
  logic solver_matrix_we,solver_randomizer_we,solver_start,solver_busy,solver_done,solver_success;
  logic [5:0] solver_row;logic [6:0] solver_col,solver_randomizer_index,solver_solution_index;
  logic [3:0] solver_matrix_value,solver_randomizer_value,solver_solution_value;

  mayo_vector_ram #(.DEPTH(AESV),.ADDR_W(12))u_public_ram(
    .clk_i,.we_i(public_we),.wr_addr_i(public_wr_addr),.wr_data_i(public_wr_data),
    .rd_addr_i(public_rd_addr),.rd_data_o(public_rd_data));
  mayo_vector_ram #(.DEPTH(V*O),.ADDR_W(9))u_l_ram(
    .clk_i,.we_i(l_we),.wr_addr_i(l_wr_addr),.wr_data_i(l_wr_data),
    .rd_addr_i(l_rd_addr),.rd_data_o(l_rd_data));
  mayo_vector_ram #(.DEPTH(K*O),.ADDR_W(7))u_vl_ram(
    .clk_i,.we_i(vl_we),.wr_addr_i(vl_wr_addr),.wr_data_i(vl_wr_data),
    .rd_addr_i(vl_rd_addr),.rd_data_o(vl_rd_data));
  mayo_vector_ram #(.DEPTH(V*K),.ADDR_W(10))u_pv_ram(
    .clk_i,.we_i(pv_we),.wr_addr_i(pv_wr_addr),.wr_data_i(pv_wr_data),
    .rd_addr_i(pv_rd_addr),.rd_data_o(pv_rd_data));
  mayo_vector_ram_2r #(.DEPTH(K*K),.ADDR_W(7))u_vp_ram(
    .clk_i,.we_i(vp_we),.wr_addr_i(vp_wr_addr),.wr_data_i(vp_wr_data),
    .rd_addr_a_i(vp_rd_addr_a),.rd_data_a_o(vp_rd_data_a),
    .rd_addr_b_i(vp_rd_addr_b),.rd_data_b_o(vp_rd_data_b));
  mayo_vector_ram #(.DEPTH(VARS),.ADDR_W(7))u_a_ram(
    .clk_i,.we_i(a_we),.wr_addr_i(a_wr_addr),.wr_data_i(a_wr_data),
    .rd_addr_i(a_rd_addr),.rd_data_o(a_rd_data));

  function automatic logic [3:0] gf_mul(input logic [3:0]a,input logic [3:0]b);
    logic [7:0]p;integer bit_i;begin p=0;
      for(bit_i=0;bit_i<4;bit_i=bit_i+1)if(b[bit_i])p=p^({4'b0,a}<<bit_i);
      for(bit_i=7;bit_i>=4;bit_i=bit_i-1)if(p[bit_i])begin p[bit_i]=0;p[bit_i-3]=p[bit_i-3]^1;p[bit_i-4]=p[bit_i-4]^1;end
      gf_mul=p[3:0];end
  endfunction
  function automatic logic [255:0] vector_scale(input logic [255:0]v,input logic [3:0]s);
    logic [255:0]z;integer e;begin for(e=0;e<64;e=e+1)z[4*e+:4]=gf_mul(v[4*e+:4],s);vector_scale=z;end
  endfunction
  function automatic logic [255:0] decode_bitsliced(input logic [255:0]raw);
    logic [255:0]z;integer e,p,l,b;begin z='0;for(e=0;e<64;e=e+1)begin l=e/32;b=e%32;
      for(p=0;p<4;p=p+1)z[4*e+p]=raw[32*(2*p+l)+b];end decode_bitsliced=z;end
  endfunction
  function automatic integer triangular_index(input integer size,input integer row,input integer col);
    begin triangular_index=row*size-(row*(row-1))/2+(col-row);end
  endfunction
  function automatic logic [255:0] emul_once(input logic [255:0]v);
    logic [255:0]z;logic [3:0]top;integer e;begin z='0;top=v[255:252];
      for(e=1;e<64;e=e+1)z[4*e+:4]=v[4*(e-1)+:4];
      z[3:0]=gf_mul(top,8);z[11:8]=z[11:8]^gf_mul(top,2);z[15:12]=z[15:12]^gf_mul(top,8);emul_once=z;end
  endfunction
  function automatic logic [255:0] emul_power(input logic [255:0]v,input integer exponent);
    logic [255:0]z;integer e;begin z=v;for(e=0;e<45;e=e+1)if(e<exponent)z=emul_once(z);emul_power=z;end
  endfunction
  function automatic logic [3:0] sig_element(input integer element_index);
    integer block,coordinate,t;logic [3:0]z;begin block=element_index/N;coordinate=element_index%N;
      if(coordinate<V)begin z=vinegar[block*V+coordinate];for(t=0;t<O;t=t+1)z=z^gf_mul(oil[coordinate*O+t],solution_q[block*O+t]);end
      else z=solution_q[block*O+coordinate-V];sig_element=z;end
  endfunction

  always_comb begin
    shake_start=0;shake_in_valid=0;shake_out_ready=0;shake_in_byte=0;shake_message_bytes=0;shake_output_bytes=0;
    case(control_q)
      S_EXP_START:begin shake_start=1;shake_message_bytes=24;shake_output_bytes=248;end
      S_MSG_START:begin shake_start=1;shake_message_bytes=message_bytes_q;shake_output_bytes=32;end
      S_SALT_START:begin shake_start=1;shake_message_bytes=80;shake_output_bytes=24;end
      S_TARGET_START:begin shake_start=1;shake_message_bytes=56;shake_output_bytes=32;end
      S_V_START:begin shake_start=1;shake_message_bytes=81;shake_output_bytes=297;end
    endcase
    if(control_q==S_EXP_FEED)begin shake_in_valid=1;shake_in_byte=secret_key[index_q];end
    else if(control_q==S_MSG_FEED)begin shake_in_valid=1;shake_in_byte=message_mem[index_q];end
    else if(control_q==S_SALT_FEED)begin shake_in_valid=1;
      if(index_q<32)shake_in_byte=digest[index_q];else if(index_q<56)shake_in_byte=external_randomizer[index_q-32];else shake_in_byte=secret_key[index_q-56];end
    else if(control_q==S_TARGET_FEED)begin shake_in_valid=1;if(index_q<32)shake_in_byte=digest[index_q];else shake_in_byte=salt[index_q-32];end
    else if(control_q==S_V_FEED)begin shake_in_valid=1;if(index_q<32)shake_in_byte=digest[index_q];else if(index_q<56)shake_in_byte=salt[index_q-32];else if(index_q<80)shake_in_byte=secret_key[index_q-56];else shake_in_byte=attempt_q[7:0];end
    if(control_q==S_EXP_OUT||control_q==S_MSG_OUT||control_q==S_SALT_OUT||control_q==S_TARGET_OUT||control_q==S_V_OUT)shake_out_ready=1;
  end
  assign aes_start=(control_q==S_AES_START);assign aes_out_ready=(control_q==S_AES_OUT);

  // Wide-vector memory schedule.  phase 0 presents addresses, phase 1 uses
  // the registered BRAM outputs, and the two dual-update states use phase 2
  // for their second independent write.
  always_comb begin:p_vector_memories
    logic [255:0]completed_group;
    integer pidx;
    public_we=0;public_wr_addr=0;public_wr_data=0;public_rd_addr=0;
    l_we=0;l_wr_addr=0;l_wr_data=0;l_rd_addr=0;
    vl_we=0;vl_wr_addr=0;vl_wr_data=0;vl_rd_addr=0;
    pv_we=0;pv_wr_addr=0;pv_wr_data=0;pv_rd_addr=0;
    vp_we=0;vp_wr_addr=0;vp_wr_data=0;vp_rd_addr_a=0;vp_rd_addr_b=0;
    a_we=0;a_wr_addr=0;a_wr_data=0;a_rd_addr=0;
    completed_group=raw_group_q;pidx=0;
    if(control_q==S_AES_OUT&&aes_out_valid&&aes_out_ready)begin
      completed_group[8*group_byte_q+:8]=aes_out_byte;
      if(group_byte_q==31)begin
        public_we=1;public_wr_addr=vector_index_q;
        public_wr_data=decode_bitsliced(completed_group);
      end
    end else if(control_q==S_INIT_L)begin
      public_rd_addr=P1V+index_q;
      if(memory_phase_q==1)begin l_we=1;l_wr_addr=index_q;l_wr_data=public_rd_data;end
    end else if(control_q==S_COMPUTE_L)begin
      pidx=triangular_index(V,r_q,c_q);public_rd_addr=pidx;
      if(memory_phase_q==0)l_rd_addr=r_q*O+j_q;
      else if(memory_phase_q==1)begin
        l_rd_addr=c_q*O+j_q;l_we=1;l_wr_addr=r_q*O+j_q;
        l_wr_data=l_rd_data^vector_scale(public_rd_data,oil[c_q*O+j_q]);
      end else begin
        l_we=1;l_wr_addr=c_q*O+j_q;
        l_wr_data=l_rd_data^vector_scale(public_rd_data,oil[r_q*O+j_q]);
      end
    end else if(control_q==S_INIT_VL)begin
      vl_we=1;vl_wr_addr=index_q;vl_wr_data='0;
    end else if(control_q==S_VL)begin
      l_rd_addr=r_q*O+c_q;vl_rd_addr=i_q*O+c_q;
      if(memory_phase_q==1)begin
        vl_we=1;vl_wr_addr=i_q*O+c_q;
        vl_wr_data=vl_rd_data^vector_scale(l_rd_data,vinegar[i_q*V+r_q]);
      end
    end else if(control_q==S_INIT_PV)begin
      pv_we=1;pv_wr_addr=index_q;pv_wr_data='0;
    end else if(control_q==S_PV)begin
      pidx=triangular_index(V,r_q,c_q);public_rd_addr=pidx;pv_rd_addr=r_q*K+j_q;
      if(memory_phase_q==1)begin
        pv_we=1;pv_wr_addr=r_q*K+j_q;
        pv_wr_data=pv_rd_data^vector_scale(public_rd_data,vinegar[j_q*V+c_q]);
      end
    end else if(control_q==S_INIT_VP)begin
      vp_we=1;vp_wr_addr=index_q;vp_wr_data='0;
    end else if(control_q==S_VP)begin
      pv_rd_addr=r_q*K+j_q;vp_rd_addr_a=i_q*K+j_q;
      if(memory_phase_q==1)begin
        vp_we=1;vp_wr_addr=i_q*K+j_q;
        vp_wr_data=vp_rd_data_a^vector_scale(pv_rd_data,vinegar[i_q*V+r_q]);
      end
    end else if(control_q==S_WHIP)begin
      vp_rd_addr_a=i_q*K+j_q;vp_rd_addr_b=j_q*K+i_q;
    end else if(control_q==S_INIT_A)begin
      a_we=1;a_wr_addr=index_q;a_wr_data='0;
    end else if(control_q==S_BUILD_A)begin
      if(memory_phase_q==0)begin vl_rd_addr=j_q*O+c_q;a_rd_addr=i_q*O+c_q;end
      else if(memory_phase_q==1)begin
        vl_rd_addr=i_q*O+c_q;a_rd_addr=j_q*O+c_q;
        a_we=1;a_wr_addr=i_q*O+c_q;
        a_wr_data=a_rd_data^emul_power(vl_rd_data,pair_shift_q);
      end else begin
        a_we=1;a_wr_addr=j_q*O+c_q;
        a_wr_data=a_rd_data^emul_power(vl_rd_data,pair_shift_q);
      end
    end else if(control_q==S_LOAD_MAT)begin
      a_rd_addr=c_q;
    end
  end

  assign out_valid_o=(control_q==S_OUTPUT);
  always_comb begin
    if(output_index_q<297)out_byte_o={sig_element(2*output_index_q+1),sig_element(2*output_index_q)};
    else out_byte_o=salt[output_index_q-297];
  end

  shake256_stream u_shake(.clk_i,.rst_ni,.start_i(shake_start),.message_bytes_i(shake_message_bytes),.output_bytes_i(shake_output_bytes),
    .in_valid_i(shake_in_valid),.in_ready_o(shake_in_ready),.in_byte_i(shake_in_byte),.out_valid_o(shake_out_valid),
    .out_ready_i(shake_out_ready),.out_byte_o(shake_out_byte),.busy_o(shake_busy),.done_o(shake_done));
  aes128_ctr_stream u_aes(.clk_i,.rst_ni,.start_i(aes_start),.key_i(seed_pk_q),.output_bytes_i(AES_BYTES),
    .out_valid_o(aes_out_valid),.out_ready_i(aes_out_ready),.out_byte_o(aes_out_byte),.busy_o(aes_busy),.done_o(aes_done));
  gf16_gauss_solver u_solver(.clk_i,.rst_ni,.matrix_we_i(solver_matrix_we),.matrix_row_i(solver_row),.matrix_col_i(solver_col),
    .matrix_value_i(solver_matrix_value),.randomizer_we_i(solver_randomizer_we),.randomizer_index_i(solver_randomizer_index),
    .randomizer_value_i(solver_randomizer_value),.start_i(solver_start),.solution_index_i(solver_solution_index),
    .solution_value_o(solver_solution_value),.busy_o(solver_busy),.done_o(solver_done),.success_o(solver_success));

  always_ff @(posedge clk_i)begin:p_sign
    logic [255:0]next_group,next_whip,shifted;logic [3:0]next_acc;integer pidx;
    if(!rst_ni)begin control_q<=S_IDLE;seed_pk_q<='0;raw_group_q<='0;target_q<='0;y_q<='0;whip_q<='0;
      message_bytes_q<=0;index_q<=0;group_byte_q<=0;vector_index_q<=0;r_q<=0;c_q<=0;j_q<=0;i_q<=0;
      pair_shift_q<=0;attempt_q<=0;output_index_q<=0;row_acc_q<=0;memory_phase_q<=0;busy_o<=0;done_o<=0;success_o<=0;
      solver_matrix_we<=0;solver_randomizer_we<=0;solver_start<=0;solver_row<=0;solver_col<=0;solver_matrix_value<=0;
      solver_randomizer_index<=0;solver_randomizer_value<=0;solver_solution_index<=0;
    end else begin
      done_o<=0;solver_matrix_we<=0;solver_randomizer_we<=0;solver_start<=0;
      if(!busy_o)begin if(message_we_i&&message_addr_i<MAX_MESSAGE_BYTES)message_mem[message_addr_i]<=message_byte_i;
        if(secret_key_we_i&&secret_key_addr_i<24)secret_key[secret_key_addr_i]<=secret_key_byte_i;
        if(randomizer_we_i&&randomizer_addr_i<24)external_randomizer[randomizer_addr_i]<=randomizer_byte_i;end
      case(control_q)
        S_IDLE:if(start_i)begin
          if(message_bytes_i>MAX_MESSAGE_BYTES)begin busy_o<=0;done_o<=1;success_o<=0;end
          else begin message_bytes_q<=message_bytes_i;index_q<=0;attempt_q<=0;busy_o<=1;success_o<=0;control_q<=S_EXP_START;end
        end
        S_EXP_START:begin index_q<=0;control_q<=S_EXP_FEED;end
        S_EXP_FEED:if(shake_in_valid&&shake_in_ready)begin if(index_q==23)begin index_q<=0;control_q<=S_EXP_OUT;end else index_q<=index_q+1;end
        S_EXP_OUT:if(shake_out_valid&&shake_out_ready)begin
          if(index_q<16)seed_pk_q[127-8*index_q-:8]<=shake_out_byte;else begin oil[2*(index_q-16)]<=shake_out_byte[3:0];oil[2*(index_q-16)+1]<=shake_out_byte[7:4];end
          if(index_q==247)begin index_q<=0;group_byte_q<=0;vector_index_q<=0;raw_group_q<='0;control_q<=S_AES_START;end else index_q<=index_q+1;end
        S_AES_START:control_q<=S_AES_OUT;
        S_AES_OUT:if(aes_out_valid&&aes_out_ready)begin next_group=raw_group_q;next_group[8*group_byte_q+:8]=aes_out_byte;raw_group_q<=next_group;
          if(group_byte_q==31)begin group_byte_q<=0;raw_group_q<='0;
            if(vector_index_q==AESV-1)begin index_q<=0;memory_phase_q<=0;control_q<=S_INIT_L;end else vector_index_q<=vector_index_q+1;end else group_byte_q<=group_byte_q+1;end
        S_INIT_L:begin
          if(memory_phase_q==0)memory_phase_q<=1;else begin memory_phase_q<=0;
            if(index_q==P2V-1)begin r_q<=0;c_q<=1;j_q<=0;control_q<=S_COMPUTE_L;end else index_q<=index_q+1;
          end
        end
        S_COMPUTE_L:begin
          if(memory_phase_q<2)memory_phase_q<=memory_phase_q+1;else begin memory_phase_q<=0;
            if(j_q==O-1)begin j_q<=0;if(c_q==V-1)begin if(r_q==V-2)begin index_q<=0;control_q<=S_MSG_START;end else begin r_q<=r_q+1;c_q<=r_q+2;end end else c_q<=c_q+1;end else j_q<=j_q+1;
          end
        end
        S_MSG_START:begin index_q<=0;if(message_bytes_q==0)control_q<=S_MSG_OUT;else control_q<=S_MSG_FEED;end
        S_MSG_FEED:if(shake_in_valid&&shake_in_ready)begin if(index_q==message_bytes_q-1)begin index_q<=0;control_q<=S_MSG_OUT;end else index_q<=index_q+1;end
        S_MSG_OUT:if(shake_out_valid&&shake_out_ready)begin digest[index_q]<=shake_out_byte;if(index_q==31)begin index_q<=0;control_q<=S_SALT_START;end else index_q<=index_q+1;end
        S_SALT_START:begin index_q<=0;control_q<=S_SALT_FEED;end
        S_SALT_FEED:if(shake_in_valid&&shake_in_ready)begin if(index_q==79)begin index_q<=0;control_q<=S_SALT_OUT;end else index_q<=index_q+1;end
        S_SALT_OUT:if(shake_out_valid&&shake_out_ready)begin salt[index_q]<=shake_out_byte;if(index_q==23)begin index_q<=0;control_q<=S_TARGET_START;end else index_q<=index_q+1;end
        S_TARGET_START:begin index_q<=0;target_q<='0;control_q<=S_TARGET_FEED;end
        S_TARGET_FEED:if(shake_in_valid&&shake_in_ready)begin if(index_q==55)begin index_q<=0;control_q<=S_TARGET_OUT;end else index_q<=index_q+1;end
        S_TARGET_OUT:if(shake_out_valid&&shake_out_ready)begin target_q[8*index_q+:8]<=shake_out_byte;if(index_q==31)begin index_q<=0;control_q<=S_V_START;end else index_q<=index_q+1;end
        S_V_START:begin index_q<=0;control_q<=S_V_FEED;end
        S_V_FEED:if(shake_in_valid&&shake_in_ready)begin if(index_q==80)begin index_q<=0;control_q<=S_V_OUT;end else index_q<=index_q+1;end
        S_V_OUT:if(shake_out_valid&&shake_out_ready)begin
          if(index_q<261)begin vinegar[(index_q/29)*V+2*(index_q%29)]<=shake_out_byte[3:0];vinegar[(index_q/29)*V+2*(index_q%29)+1]<=shake_out_byte[7:4];end
          else begin solve_randomness[2*(index_q-261)]<=shake_out_byte[3:0];solve_randomness[2*(index_q-261)+1]<=shake_out_byte[7:4];end
          if(index_q==296)begin index_q<=0;memory_phase_q<=0;control_q<=S_INIT_VL;end else index_q<=index_q+1;end
        S_INIT_VL:begin if(index_q==K*O-1)begin i_q<=0;r_q<=0;c_q<=0;memory_phase_q<=0;control_q<=S_VL;end else index_q<=index_q+1;end
        S_VL:begin
          if(memory_phase_q==0)memory_phase_q<=1;else begin memory_phase_q<=0;
            if(c_q==O-1)begin c_q<=0;if(r_q==V-1)begin r_q<=0;if(i_q==K-1)begin index_q<=0;control_q<=S_INIT_PV;end else i_q<=i_q+1;end else r_q<=r_q+1;end else c_q<=c_q+1;
          end
        end
        S_INIT_PV:begin if(index_q==V*K-1)begin r_q<=0;c_q<=0;j_q<=0;memory_phase_q<=0;control_q<=S_PV;end else index_q<=index_q+1;end
        S_PV:begin
          if(memory_phase_q==0)memory_phase_q<=1;else begin memory_phase_q<=0;
            if(j_q==K-1)begin j_q<=0;if(c_q==V-1)begin if(r_q==V-1)begin index_q<=0;control_q<=S_INIT_VP;end else begin r_q<=r_q+1;c_q<=r_q+1;end end else c_q<=c_q+1;end else j_q<=j_q+1;
          end
        end
        S_INIT_VP:begin if(index_q==K*K-1)begin i_q<=0;j_q<=0;r_q<=0;memory_phase_q<=0;control_q<=S_VP;end else index_q<=index_q+1;end
        S_VP:begin
          if(memory_phase_q==0)memory_phase_q<=1;else begin memory_phase_q<=0;
            if(r_q==V-1)begin r_q<=0;if(j_q==K-1)begin j_q<=0;if(i_q==K-1)begin i_q<=K-1;j_q<=K-1;whip_q<='0;control_q<=S_WHIP;end else i_q<=i_q+1;end else j_q<=j_q+1;end else r_q<=r_q+1;
          end
        end
        S_WHIP:begin
          if(memory_phase_q==0)memory_phase_q<=1;else begin memory_phase_q<=0;
            next_whip=emul_once(whip_q)^vp_rd_data_a;if(i_q!=j_q)next_whip=next_whip^vp_rd_data_b;whip_q<=next_whip;
            if(j_q==K-1)begin if(i_q==0)begin y_q<=target_q^next_whip;index_q<=0;control_q<=S_INIT_A;end else begin i_q<=i_q-1;j_q<=i_q-1;end end else j_q<=j_q+1;
          end
        end
        S_INIT_A:begin if(index_q==VARS-1)begin i_q<=0;j_q<=K-1;c_q<=0;pair_shift_q<=0;memory_phase_q<=0;control_q<=S_BUILD_A;end else index_q<=index_q+1;end
        S_BUILD_A:begin
          if(memory_phase_q==0)memory_phase_q<=1;
          else if(memory_phase_q==1&&i_q!=j_q)memory_phase_q<=2;
          else begin memory_phase_q<=0;
            if(c_q==O-1)begin c_q<=0;pair_shift_q<=pair_shift_q+1;if(j_q==i_q)begin if(i_q==K-1)begin index_q<=0;control_q<=S_LOAD_R;end else begin i_q<=i_q+1;j_q<=K-1;end end else j_q<=j_q-1;end else c_q<=c_q+1;
          end
        end
        S_LOAD_R:begin solver_randomizer_we<=1;solver_randomizer_index<=index_q;solver_randomizer_value<=solve_randomness[index_q];
          if(index_q==VARS-1)begin r_q<=0;c_q<=0;row_acc_q<=0;control_q<=S_LOAD_MAT;end else index_q<=index_q+1;end
        S_LOAD_MAT:begin
          if(memory_phase_q==0)memory_phase_q<=1;else begin memory_phase_q<=0;
            solver_matrix_we<=1;solver_row<=r_q;solver_col<=c_q;solver_matrix_value<=a_rd_data[4*r_q+:4];
            next_acc=row_acc_q^gf_mul(a_rd_data[4*r_q+:4],solve_randomness[c_q]);row_acc_q<=next_acc;
            if(c_q==VARS-1)begin c_q<=0;control_q<=S_LOAD_RHS;end else c_q<=c_q+1;
          end
        end
        S_LOAD_RHS:begin solver_matrix_we<=1;solver_row<=r_q;solver_col<=VARS;solver_matrix_value<=y_q[4*r_q+:4]^row_acc_q;
          row_acc_q<=0;if(r_q==63)control_q<=S_SOLVE_START;else begin r_q<=r_q+1;control_q<=S_LOAD_MAT;end end
        S_SOLVE_START:begin solver_start<=1;control_q<=S_SOLVE_WAIT;end
        S_SOLVE_WAIT:if(solver_done)begin if(solver_success)begin index_q<=0;solver_solution_index<=0;control_q<=S_COPY_SOLUTION;end
          else if(attempt_q==255)begin success_o<=0;control_q<=S_FINISH;end else begin attempt_q<=attempt_q+1;control_q<=S_V_START;end end
        S_COPY_SOLUTION:begin solution_q[index_q]<=solver_solution_value;if(index_q==VARS-1)begin output_index_q<=0;success_o<=1;control_q<=S_OUTPUT;end
          else begin index_q<=index_q+1;solver_solution_index<=index_q+1;end end
        S_OUTPUT:if(out_valid_o&&out_ready_i)begin if(output_index_q==320)control_q<=S_FINISH;else output_index_q<=output_index_q+1;end
        S_FINISH:begin busy_o<=0;done_o<=1;control_q<=S_IDLE;end
        default:begin control_q<=S_IDLE;busy_o<=0;done_o<=1;success_o<=0;end
      endcase
    end
  end
endmodule
