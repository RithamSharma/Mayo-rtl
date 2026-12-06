// One independent output-column memory. Synchronous read, independent write.
// The fast MM2 scheduler issues different addresses on consecutive cycles,
// so read/write collision semantics are never used for computation.
// No array reset: the top-level requests one deterministic scrub write/cycle.
module accumulator_bank #(
    parameter integer DEPTH=8
)(input wire clk, input wire clear_rd,
    input wire rd_en,input wire [2:0] rd_addr,output reg [255:0] rd_data,
    input wire wr_en,input wire [2:0] wr_addr,input wire [255:0] wr_data);
    // Shallow banks deliberately allow the synthesizer to choose LUTRAM/FFs.
    // Do not force a whole BRAM tile for a handful of 256-bit entries.
    reg [255:0] mem[0:DEPTH-1];
    always @(posedge clk) begin
        if(wr_en) mem[int'(wr_addr)]<=wr_data;
        // The output register can hold an unsymmetrized intermediate C
        // entry. Clear the register independently of the inferred RAM.
        if(clear_rd) rd_data<=0;
        else if(rd_en) rd_data<=mem[int'(rd_addr)];
    end
    // synthesis translate_off
    always @(posedge clk) begin
        if(wr_en) assert(int'(wr_addr)<DEPTH) else $fatal(1,"write address range");
        if(rd_en) assert(int'(rd_addr)<DEPTH) else $fatal(1,"read address range");
        assert(!(rd_en&&wr_en&&rd_addr==wr_addr)) else $fatal(1,"RAM collision");
    end
    // synthesis translate_on
endmodule
