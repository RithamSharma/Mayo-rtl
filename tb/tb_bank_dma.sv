`timescale 1ns/1ps
module tb_bank_dma;
  import mayo_pkg::*;
  localparam integer K=2,M=4,BANKS=4,DEPTH=8,WW=M*4,AW=$clog2(DEPTH),BW=$clog2(BANKS);
  logic clk=0,rst_n=0,start,busy,done,fault;
  logic [K*BW-1:0] ab,bb,db;
  logic [K*AW-1:0] aa,ba,da;
  logic [K*3-1:0] op;
  logic [K-1:0] clear,alu_valid,alu_rvalid,alu_busy;
  logic [K*8-1:0] exp;
  logic [K*WW-1:0] alu_a,alu_b,alu_result;
  logic [BANKS-1:0] den,dwe,hen,hwe,men,mwe;
  logic [BANKS*AW-1:0] daddr,haddr,maddr;
  logic [BANKS*WW-1:0] dwdata,hwdata,mwdata,mrdata;
  always #5 clk=~clk;
  assign men=busy?den:hen;assign mwe=busy?dwe:hwe;
  assign maddr=busy?daddr:haddr;assign mwdata=busy?dwdata:hwdata;
  mayo_memory_wrapper #(.BANKS(BANKS),.DEPTH(DEPTH),.WORD_W(WW),.ADDR_W(AW)) mem(
    .clk_i(clk),.rst_ni(rst_n),.scrub_i(1'b0),.en_i(men),.we_i(mwe),.addr_i(maddr),
    .wdata_i(mwdata),.rdata_o(mrdata),.scrub_busy_o(),.scrub_done_o());
  mayo_alu_block #(.K(K),.M(M)) alus(.clk_i(clk),.rst_ni(rst_n),.zeroize_i(1'b0),.valid_i(alu_valid),
    .op_i(op),.clear_acc_i(clear),.exponent_i(exp),.a_i(alu_a),.b_i(alu_b),
    .result_o(alu_result),.result_valid_o(alu_rvalid),.busy_o(alu_busy));
  mayo_bank_dma #(.K(K),.M(M),.BANKS(BANKS),.DEPTH(DEPTH)) dma(
    .clk_i(clk),.rst_ni(rst_n),.zeroize_i(1'b0),.start_i(start),.src_a_bank_i(ab),.src_b_bank_i(bb),
    .dst_bank_i(db),.src_a_addr_i(aa),.src_b_addr_i(ba),.dst_addr_i(da),
    .op_i(op),.clear_acc_i(clear),.exponent_i(exp),.busy_o(busy),.done_o(done),.fault_o(fault),
    .mem_en_o(den),.mem_we_o(dwe),.mem_addr_o(daddr),.mem_wdata_o(dwdata),.mem_rdata_i(mrdata),
    .alu_valid_o(alu_valid),.alu_op_o(),.alu_clear_acc_o(),.alu_exponent_o(),
    .alu_a_o(alu_a),.alu_b_o(alu_b),.alu_result_i(alu_result),.alu_result_valid_i(alu_rvalid));
  task automatic wr(input integer bank,input integer addr,input logic[WW-1:0] data);
    begin
      @(negedge clk);hen='0;hwe='0;haddr='0;hwdata='0;hen[bank]=1;hwe[bank]=1;
      haddr[bank*AW+:AW]=addr;hwdata[bank*WW+:WW]=data;
      @(negedge clk);hen='0;hwe='0;
    end
  endtask
  task automatic rdcheck(input integer bank,input integer addr,input logic[WW-1:0] data);
    begin
      @(negedge clk);hen[bank]=1;haddr[bank*AW+:AW]=addr;
      @(negedge clk);hen='0;
      if(mrdata[bank*WW+:WW]!==data)$fatal(1,"DMA result mismatch bank %0d",bank);
    end
  endtask
  initial begin
    start=0;ab=0;bb=0;db=0;aa=0;ba=0;da=0;op=0;clear=0;exp=0;
    hen=0;hwe=0;haddr=0;hwdata=0;
    repeat(2)@(negedge clk);rst_n=1;
    wr(0,1,16'h1234);wr(1,2,16'hffff);wr(1,1,16'h5678);wr(2,2,16'h1111);
    ab[0*BW+:BW]=0;aa[0*AW+:AW]=1;bb[0*BW+:BW]=1;ba[0*AW+:AW]=2;db[0*BW+:BW]=2;da[0*AW+:AW]=3;
    ab[1*BW+:BW]=1;aa[1*AW+:AW]=1;bb[1*BW+:BW]=2;ba[1*AW+:AW]=2;db[1*BW+:BW]=3;da[1*AW+:AW]=3;
    op[0*3+:3]=ALU_ADD;op[1*3+:3]=ALU_ADD;
    @(negedge clk);start=1;@(negedge clk);start=0;wait(done);
    if(fault)$fatal(1,"valid DMA descriptor faulted");
    rdcheck(2,3,16'hedcb);rdcheck(3,3,16'h4769);
    $display("PASS tb_bank_dma");$finish;
  end
endmodule
