// Test-only wrapper. Exposes a completed B row before any MM2 updates.
module matrix_test_top #(
    parameter integer LANES=64,COLS=8,TRIANGULAR=0
)(input wire clk,rst,start,scrub,input wire [5:0] scrub_addr,
    input wire oil_we,input wire [5:0] oil_addr,input wire [31:0] oil_data,
    input wire coeff_valid,output wire coeff_ready,input wire [255:0] coeff_bits,
    input wire [12:0] coeff_tag,output wire done,
    input wire p3_req,input wire [2:0] p3_i,p3_j,output wire [255:0] p3_bits,
    output wire debug_complete,output wire [5:0] debug_row_index,
    output wire [2047:0] debug_row);
    wire mm1_active,mm2_active;
    mayo_matrix_engine #(.LANES(LANES),.COLS(COLS),.TRIANGULAR(TRIANGULAR))
        dut(.*);
    assign debug_complete=dut.state==2 && dut.mm2_i==0 &&
        dut.group_q==0 && dut.lane_q==0 && !dut.second_term;
    assign debug_row_index=dut.row_q;
    for(genvar g=0;g<8;g=g+1) begin: expose
        assign debug_row[256*g+:256]=dut.row_acc[g];
    end
endmodule
