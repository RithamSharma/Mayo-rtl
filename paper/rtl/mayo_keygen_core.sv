`timescale 1ns/1ps

// Complete deterministic PAPER_2024 MAYO1 CompactKeyGen datapath.
// A trusted random source supplies seed_sk; this core deterministically emits
// compact_pk = seed_pk || Encode(Upper(P3)).
module mayo_keygen_core (
  input  logic         clk_i,
  input  logic         rst_ni,
  input  logic         start_i,
  input  logic [191:0] seed_sk_i,       // byte i is [8*i +: 8]
  output logic         out_valid_o,
  input  logic         out_ready_i,
  output logic [7:0]   out_byte_o,
  output logic         busy_o,
  output logic         done_o
);
  localparam integer V = 58;
  localparam integer O = 8;
  localparam integer P1_VECTORS = V*(V+1)/2; // 1711
  localparam integer P2_VECTORS = V*O;       // 464
  localparam integer PUBLIC_VECTORS = P1_VECTORS + P2_VECTORS;
  localparam integer AES_BYTES = PUBLIC_VECTORS*32;

  typedef enum logic [3:0] {
    S_IDLE, S_SHAKE_START, S_SHAKE_FEED, S_SHAKE_OUTPUT,
    S_AES_START, S_AES_OUTPUT, S_INIT_PO, S_P1O,
    S_INIT_FULL, S_FULL, S_OUTPUT_SEED, S_OUTPUT_P3
  } state_e;
  state_e control_q;

  logic [127:0] seed_pk_q;
  logic [3:0] oil [0:V*O-1];
  logic [255:0] full_vectors [0:O*O-1];
  logic public_we,po_we;
  logic [11:0] public_wr_addr,public_rd_addr;
  logic [8:0] po_wr_addr,po_rd_addr;
  logic [255:0] public_wr_data,public_rd_data,po_wr_data,po_rd_data;
  logic [255:0] bitsliced_group_q;
  integer input_index_q;
  integer output_index_q;
  integer group_byte_q;
  integer public_index_q;
  integer init_index_q;
  integer r_q;
  integer c_q;
  integer j_q;
  integer p3_byte_q;
  logic memory_phase_q;

  logic shake_start;
  logic shake_in_valid;
  logic shake_in_ready;
  logic [7:0] shake_in_byte;
  logic shake_out_valid;
  logic shake_out_ready;
  logic [7:0] shake_out_byte;
  logic shake_busy;
  logic shake_done;
  logic aes_start;
  logic aes_out_valid;
  logic aes_out_ready;
  logic [7:0] aes_out_byte;
  logic aes_busy;
  logic aes_done;
  logic [255:0] p3_packed;
  logic [255:0] p3_bitsliced;

  // Eight 32-bit banks form each 256-bit logical word.  The explicit wrapper
  // guarantees Spartan-7 block-RAM inference and a one-cycle read latency.
  mayo_vector_ram #(.DEPTH(PUBLIC_VECTORS),.ADDR_W(12))u_public_ram(
    .clk_i,.we_i(public_we),.wr_addr_i(public_wr_addr),.wr_data_i(public_wr_data),
    .rd_addr_i(public_rd_addr),.rd_data_o(public_rd_data));
  mayo_vector_ram #(.DEPTH(V*O),.ADDR_W(9))u_po_ram(
    .clk_i,.we_i(po_we),.wr_addr_i(po_wr_addr),.wr_data_i(po_wr_data),
    .rd_addr_i(po_rd_addr),.rd_data_o(po_rd_data));

  function automatic logic [3:0] gf_mul(
    input logic [3:0] a,
    input logic [3:0] b
  );
    logic [7:0] p;
    integer bit_i;
    begin
      p=0;
      for(bit_i=0;bit_i<4;bit_i=bit_i+1)
        if(b[bit_i]) p=p^({4'b0,a}<<bit_i);
      for(bit_i=7;bit_i>=4;bit_i=bit_i-1)
        if(p[bit_i]) begin
          p[bit_i]=0;p[bit_i-3]=p[bit_i-3]^1'b1;
          p[bit_i-4]=p[bit_i-4]^1'b1;
        end
      gf_mul=p[3:0];
    end
  endfunction

  function automatic logic [255:0] vector_scale(
    input logic [255:0] vector,
    input logic [3:0] scalar
  );
    logic [255:0] result;
    integer lane_i;
    begin
      for(lane_i=0;lane_i<64;lane_i=lane_i+1)
        result[4*lane_i +:4]=gf_mul(vector[4*lane_i +:4],scalar);
      vector_scale=result;
    end
  endfunction

  function automatic logic [255:0] decode_bitsliced(
    input logic [255:0] raw
  );
    logic [255:0] result;
    integer element_i;
    integer plane_i;
    integer leg_i;
    integer bit_i;
    begin
      result='0;
      for(element_i=0;element_i<64;element_i=element_i+1) begin
        leg_i=element_i/32;
        bit_i=element_i%32;
        for(plane_i=0;plane_i<4;plane_i=plane_i+1)
          result[4*element_i+plane_i]=raw[32*(2*plane_i+leg_i)+bit_i];
      end
      decode_bitsliced=result;
    end
  endfunction

  function automatic logic [255:0] encode_bitsliced(
    input logic [255:0] packed_vector
  );
    logic [255:0] result;
    integer element_i;
    integer plane_i;
    integer leg_i;
    integer bit_i;
    begin
      result='0;
      for(element_i=0;element_i<64;element_i=element_i+1) begin
        leg_i=element_i/32;
        bit_i=element_i%32;
        for(plane_i=0;plane_i<4;plane_i=plane_i+1)
          result[32*(2*plane_i+leg_i)+bit_i]=packed_vector[4*element_i+plane_i];
      end
      encode_bitsliced=result;
    end
  endfunction

  function automatic integer triangular_index(
    input integer size,
    input integer row,
    input integer col
  );
    begin
      triangular_index=row*size-(row*(row-1))/2+(col-row);
    end
  endfunction

  assign shake_start=(control_q==S_SHAKE_START);
  assign shake_in_valid=(control_q==S_SHAKE_FEED);
  assign shake_in_byte=seed_sk_i[8*input_index_q +:8];
  assign shake_out_ready=(control_q==S_SHAKE_OUTPUT);
  assign aes_start=(control_q==S_AES_START);
  assign aes_out_ready=(control_q==S_AES_OUTPUT);

  always_comb begin : p_vector_memories
    logic [255:0] completed_group;
    integer p1_index;
    p1_index=0;
    public_we=0;public_wr_addr=0;public_wr_data=0;public_rd_addr=0;
    po_we=0;po_wr_addr=0;po_wr_data=0;po_rd_addr=0;
    completed_group=bitsliced_group_q;
    if(control_q==S_AES_OUTPUT&&aes_out_valid&&aes_out_ready)begin
      completed_group[8*group_byte_q+:8]=aes_out_byte;
      if(group_byte_q==31)begin
        public_we=1;public_wr_addr=public_index_q;
        public_wr_data=decode_bitsliced(completed_group);
      end
    end else if(control_q==S_INIT_PO)begin
      public_rd_addr=P1_VECTORS+init_index_q;
      if(memory_phase_q)begin po_we=1;po_wr_addr=init_index_q;po_wr_data=public_rd_data;end
    end else if(control_q==S_P1O)begin
      p1_index=triangular_index(V,r_q,c_q);
      public_rd_addr=p1_index;po_rd_addr=r_q*O+j_q;
      if(memory_phase_q)begin
        po_we=1;po_wr_addr=r_q*O+j_q;
        po_wr_data=po_rd_data^vector_scale(public_rd_data,oil[c_q*O+j_q]);
      end
    end else if(control_q==S_FULL)begin
      po_rd_addr=j_q*O+c_q;
    end
  end

  always_comb begin
    p3_packed=full_vectors[r_q*O+c_q];
    if(r_q!=c_q) p3_packed=p3_packed^full_vectors[c_q*O+r_q];
    p3_bitsliced=encode_bitsliced(p3_packed);
    out_valid_o=1'b0;
    out_byte_o=8'h00;
    if(control_q==S_OUTPUT_SEED) begin
      out_valid_o=1'b1;
      out_byte_o=seed_pk_q[127-8*output_index_q -:8];
    end else if(control_q==S_OUTPUT_P3) begin
      out_valid_o=1'b1;
      out_byte_o=p3_bitsliced[8*p3_byte_q +:8];
    end
  end

  shake256_stream u_shake (
    .clk_i,.rst_ni,.start_i(shake_start),.message_bytes_i(32'd24),
    .output_bytes_i(32'd248),.in_valid_i(shake_in_valid),
    .in_ready_o(shake_in_ready),.in_byte_i(shake_in_byte),
    .out_valid_o(shake_out_valid),.out_ready_i(shake_out_ready),
    .out_byte_o(shake_out_byte),.busy_o(shake_busy),.done_o(shake_done)
  );

  aes128_ctr_stream u_aes_ctr (
    .clk_i,.rst_ni,.start_i(aes_start),.key_i(seed_pk_q),
    .output_bytes_i(AES_BYTES),.out_valid_o(aes_out_valid),
    .out_ready_i(aes_out_ready),.out_byte_o(aes_out_byte),
    .busy_o(aes_busy),.done_o(aes_done)
  );

  always_ff @(posedge clk_i) begin : p_keygen
    logic [255:0] next_group;
    integer p1_index;
    if(!rst_ni) begin
      control_q<=S_IDLE;seed_pk_q<='0;bitsliced_group_q<='0;
      input_index_q<=0;output_index_q<=0;group_byte_q<=0;
      public_index_q<=0;init_index_q<=0;r_q<=0;c_q<=0;j_q<=0;
      p3_byte_q<=0;memory_phase_q<=0;busy_o<=0;done_o<=0;
    end else begin
      done_o<=1'b0;
      case(control_q)
        S_IDLE: if(start_i) begin
          input_index_q<=0;output_index_q<=0;busy_o<=1'b1;
          control_q<=S_SHAKE_START;
        end
        S_SHAKE_START: control_q<=S_SHAKE_FEED;
        S_SHAKE_FEED: if(shake_in_valid&&shake_in_ready) begin
          if(input_index_q==23) begin
            output_index_q<=0;control_q<=S_SHAKE_OUTPUT;
          end else input_index_q<=input_index_q+1;
        end
        S_SHAKE_OUTPUT: if(shake_out_valid&&shake_out_ready) begin
          if(output_index_q<16)
            seed_pk_q[127-8*output_index_q -:8]<=shake_out_byte;
          else begin
            oil[2*(output_index_q-16)]<=shake_out_byte[3:0];
            oil[2*(output_index_q-16)+1]<=shake_out_byte[7:4];
          end
          if(output_index_q==247) begin
            output_index_q<=0;group_byte_q<=0;public_index_q<=0;
            bitsliced_group_q<='0;control_q<=S_AES_START;
          end else output_index_q<=output_index_q+1;
        end
        S_AES_START: control_q<=S_AES_OUTPUT;
        S_AES_OUTPUT: if(aes_out_valid&&aes_out_ready) begin
          next_group=bitsliced_group_q;
          next_group[8*group_byte_q +:8]=aes_out_byte;
          bitsliced_group_q<=next_group;
          if(group_byte_q==31) begin
            group_byte_q<=0;bitsliced_group_q<='0;
            if(public_index_q==PUBLIC_VECTORS-1) begin
              init_index_q<=0;memory_phase_q<=0;control_q<=S_INIT_PO;
            end else public_index_q<=public_index_q+1;
          end else group_byte_q<=group_byte_q+1;
        end
        S_INIT_PO: begin
          if(!memory_phase_q)memory_phase_q<=1;else begin
            memory_phase_q<=0;
            if(init_index_q==P2_VECTORS-1) begin
              r_q<=0;c_q<=0;j_q<=0;control_q<=S_P1O;
            end else init_index_q<=init_index_q+1;
          end
        end
        S_P1O: begin
          if(!memory_phase_q)memory_phase_q<=1;else begin
            memory_phase_q<=0;
            if(j_q==O-1) begin
              j_q<=0;
              if(c_q==V-1) begin
                if(r_q==V-1) begin
                  init_index_q<=0;control_q<=S_INIT_FULL;
                end else begin
                  r_q<=r_q+1;c_q<=r_q+1;
                end
              end else c_q<=c_q+1;
            end else j_q<=j_q+1;
          end
        end
        S_INIT_FULL: begin
          full_vectors[init_index_q]<='0;
          if(init_index_q==O*O-1) begin
            r_q<=0;c_q<=0;j_q<=0;memory_phase_q<=0;control_q<=S_FULL;
          end else init_index_q<=init_index_q+1;
        end
        S_FULL: begin
          if(!memory_phase_q)memory_phase_q<=1;else begin
            memory_phase_q<=0;
            full_vectors[r_q*O+c_q]<=full_vectors[r_q*O+c_q]^
              vector_scale(po_rd_data,oil[j_q*O+r_q]);
            if(j_q==V-1) begin
              j_q<=0;
              if(c_q==O-1) begin
                c_q<=0;
                if(r_q==O-1) begin
                  r_q<=0;c_q<=0;output_index_q<=0;control_q<=S_OUTPUT_SEED;
                end else r_q<=r_q+1;
              end else c_q<=c_q+1;
            end else j_q<=j_q+1;
          end
        end
        S_OUTPUT_SEED: if(out_valid_o&&out_ready_i) begin
          if(output_index_q==15) begin
            r_q<=0;c_q<=0;p3_byte_q<=0;control_q<=S_OUTPUT_P3;
          end else output_index_q<=output_index_q+1;
        end
        S_OUTPUT_P3: if(out_valid_o&&out_ready_i) begin
          if(p3_byte_q==31) begin
            p3_byte_q<=0;
            if(c_q==O-1) begin
              if(r_q==O-1) begin
                busy_o<=1'b0;done_o<=1'b1;control_q<=S_IDLE;
              end else begin r_q<=r_q+1;c_q<=r_q+1;end
            end else c_q<=c_q+1;
          end else p3_byte_q<=p3_byte_q+1;
        end
        default: begin control_q<=S_IDLE;busy_o<=0;done_o<=1;end
      endcase
    end
  end
endmodule
