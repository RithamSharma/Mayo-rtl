// Extracted from corrected RTL; not the full accelerator.
module ram_mapping_smoke(
 input clk, input linear_we, linear_re, full_we, full_re,
 input [9:0] linear_addr, input [7:0] full_addr,
 input [255:0] linear_wdata, full_wdata,
 output reg [255:0] linear_q,full_q
);
localparam LINEAR_VECTORS=949, FULL_VECTORS=169;
    (* ram_style = "block" *) logic [255:0] p1o_plus_p2 [0:LINEAR_VECTORS-1];
    (* ram_style = "block" *) logic [255:0] full [0:FULL_VECTORS-1];
    // Synchronous single-port RAM templates: read OR write per memory per
    // edge. No reset on either the array or the RAM read register; no reliance
    // on device-specific read-during-write behavior.
    always @(posedge clk) begin
        if (linear_we) p1o_plus_p2[linear_addr] <= linear_wdata;
        else if (linear_re) linear_q <= p1o_plus_p2[linear_addr];
    end
    always @(posedge clk) begin
        if (full_we) full[full_addr] <= full_wdata;
        else if (full_re) full_q <= full[full_addr];
    end
endmodule
