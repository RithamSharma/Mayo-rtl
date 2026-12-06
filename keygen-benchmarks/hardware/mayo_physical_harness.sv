// Clock-only FPGA timing harness for the unchanged Round-1 MAYO1 cores.
// This is a synthetic on-chip source/sink, NOT an entropy source, board
// interface, cryptographic testbench, or new latency measurement method.
module mayo_physical_harness #(
    parameter integer FAST = 0
)(
    input wire clk
);
    // A real 7-series global clock buffer inside the implemented design.
    // Its placement is fixed identically in the Tcl flow.
    wire core_clk;
    BUFG clk_buf (.I(clk), .O(core_clk));

    // All signals entering the cryptographic core originate from flip-flops.
    // A saturated boot counter provides a synchronous startup reset, and a
    // completed key generation triggers another reset for subsequent runs.
    reg [3:0] boot_q = 4'd0;
    reg rst_q = 1'b1;
    reg start_q = 1'b0;
    reg out_ready_q = 1'b0;

    // Nonzero, changing 192-bit deterministic stimulus. Never use this
    // synthetic sequence as a real secret seed or cryptographic RNG.
    reg [191:0] seed_q = 192'h0123456789abcdef_0123456789abcdef_0123456789abcdef;

    // Preserve the complete public interface of each original core.
    wire ready, out_valid, out_secret, out_last, done;
    wire [7:0] out_data;
    wire [31:0] cycles, aes_cycles, mm1_cycles, mm2_cycles, stall_cycles;
    wire [31:0] producer_stall_cycles;

    // Observe every output at a flip-flop boundary. DONT_TOUCH prevents
    // synthesis/implementation from deleting these unconnected observers.
    // These registers are benchmark infrastructure, not part of KeyGen.
    (* DONT_TOUCH = "TRUE" *) reg [172:0] capture_q;
    (* DONT_TOUCH = "TRUE" *) reg [31:0] fast_capture_q;

    always @(posedge core_clk) begin
        // Initialize reset during startup; later reset only after completion.
        if (boot_q != 4'hf)
            boot_q <= boot_q + 1'b1;
        rst_q <= (boot_q != 4'hf) || done;

        // Start only when the core advertises readiness. Suppress a second
        // pulse on the acceptance edge and suppress starts around reset.
        start_q <= ready && !rst_q && !start_q && !done;

        // Keep backpressure dynamic so out_ready logic cannot be folded away.
        // This harness is NOT used for cycle measurement: existing KAT/RTL
        // tests retain their original specified ready/stall conditions.
        out_ready_q <= seed_q[0] | seed_q[1];

        // A short feedback shift network avoids a 192-bit carry chain.
        seed_q <= {seed_q[190:0], seed_q[191] ^ seed_q[6] ^
                   seed_q[2] ^ seed_q[1]};

        // Sample all output data, handshake flags and original counters.
        capture_q <= {ready,out_valid,out_data,out_secret,out_last,done,
                      cycles,aes_cycles,mm1_cycles,mm2_cycles,stall_cycles};
        fast_capture_q <= producer_stall_cycles;
    end

    // The selected core sees the same physical source and sink structure;
    // the exact parameters are those in the original fair_vivado.tcl.
    generate
        if (FAST != 0) begin : g_fast
            (* KEEP_HIERARCHY = "TRUE" *)
            mayo_keygen_fast_top #(
                .LANES(64), .COLS(8), .AES_CORES(2), .AES_PIPELINED(1),
                .SHARED_KEYS(1), .TRIANGULAR(0), .SHARED(1), .FUSED(1),
                .FIFO_DEPTH(4), .COUNTERS(1), .PREFETCH(0)
            ) keygen_core (
                .clk(core_clk), .rst(rst_q), .start(start_q), .seed(seed_q),
                .ready(ready), .out_valid(out_valid), .out_ready(out_ready_q),
                .out_data(out_data), .out_secret(out_secret), .out_last(out_last),
                .done(done), .cycles(cycles), .aes_cycles(aes_cycles),
                .mm1_cycles(mm1_cycles), .mm2_cycles(mm2_cycles),
                .stall_cycles(stall_cycles),
                .producer_stall_cycles(producer_stall_cycles)
            );
        end else begin : g_baseline
            (* KEEP_HIERARCHY = "TRUE" *)
            mayo_keygen_top #(
                .LANES(16), .COLS(2), .SHARED(0), .FUSED(0),
                .STREAM_ROWS(0), .TRIANGULAR(0)
            ) keygen_core (
                .clk(core_clk), .rst(rst_q), .start(start_q), .seed(seed_q),
                .ready(ready), .out_valid(out_valid), .out_ready(out_ready_q),
                .out_data(out_data), .out_secret(out_secret), .out_last(out_last),
                .done(done), .cycles(cycles), .aes_cycles(aes_cycles),
                .mm1_cycles(mm1_cycles), .mm2_cycles(mm2_cycles),
                .stall_cycles(stall_cycles)
            );
            // The baseline has no producer-specific counter.
            assign producer_stall_cycles = 32'b0;
        end
    endgenerate
endmodule
