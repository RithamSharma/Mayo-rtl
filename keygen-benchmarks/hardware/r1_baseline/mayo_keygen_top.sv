// Round-1 MAYO1 CompactKeyGen, seed-injected core (not a randomness source).
// Byte zero is the least-significant byte on every packed external bus.
// Output stream is 1168 public-key bytes, then 24 secret-key bytes.
// A transaction is accepted only on start && ready. Output advances only
// on out_valid && out_ready. done is pulsed after post-transaction scrubbing.
// STREAM_ROWS=0 retains a full P1*O matrix (comparison baseline).
// STREAM_ROWS=1 interleaves P1/P2 counter contexts and consumes one row.
// TRIANGULAR=1 combines diagonal/off-diagonal updates directly;
// TRIANGULAR=0 computes full O^T*B and combines symmetric entries on output.
// LANES and COLS independently select polynomial and MM1 column parallelism.
module mayo_keygen_top #(
    parameter integer LANES=16,
    parameter integer COLS=2,
    parameter integer SHARED=1,
    parameter integer FUSED=1,
    parameter integer STREAM_ROWS=1,
    parameter integer TRIANGULAR=1
)(
    input wire clk,rst,start,
    input wire [191:0] seed,
    output wire ready,
    output wire out_valid,
    input wire out_ready,
    output reg [7:0] out_data,
    output wire out_secret,
    output wire out_last,
    output reg done,
    output reg [31:0] cycles,aes_cycles,mm1_cycles,mm2_cycles,stall_cycles
);
    // Four bits per GF(16) coefficient; a chunk is LANES independent fields.
    localparam integer W=4*LANES;
    // One packed word per output pair: 8*9/2 or 8*8 entries.
    localparam integer ACC_DEPTH=(TRIANGULAR!=0)?36:64;
    // Enumerated stages describe the producer, consumer and serialization.
    localparam [4:0] SCRUB=0,IDLE=1,SHAKE_START=2,SHAKE_WAIT=3,
        AES_START=4,AES_WAIT=5,MM1=6,P2_ADD=7,STORE_B=8,
        LOAD_B=9,LOAD_CAPTURE=10,C_READ=11,C_CAPTURE=12,
        C_MAC=13,C_WRITE=14,PK_SEED=15,OUT_READ=16,OUT_CAPTURE=17,
        OUT_SYM_READ=18,OUT_SYM_CAPTURE=19,PK_WORD=20,SK=21;
    // Only one FSM state owns each datapath/memory operation at a time.
    reg [4:0] state;
    reg finishing; // A reset aborts the operation; only completed work pulses done.
    // Preserve the compact secret seed until its exact bytes are output.
    reg [191:0] seed_q;
    // Public seed is both AES encryption key and prefix of compact pk.
    reg [127:0] seed_pk;
    // O is 58x8 nibbles. This small cache needs multiple concurrent scalars.
    // Register storage is intentional; memory bandwidth depends on COLS.
    reg [1855:0] oil;
    reg [5:0] row_q,col_q; // P1 indices; col_q >= row_q skips the implicit zero triangle.
    reg [2:0] b_col; // P2 column or baseline intermediate transfer column.
    reg [2:0] col_group; // First active output column in MM1.
    reg [5:0] lane_q; // First active polynomial lane of the current chunk.
    reg [2:0] i_q,j_q; // MM2 or public-key triangular pair.
    reg second_term; // Off-diagonal has a second product; diagonal never does.
    reg [12:0] p1_ctr,p2_ctr; // Independent counters, 0..3421 and 3422..4349.
    reg use_p2,half_q; // Select counter context and low/high 128-bit half.
    reg [127:0] half_word;
    reg [255:0] packed_word; // AES bytes, before bitsliced-to-nibble wiring.
    wire [255:0] coeff;
    bitslice_decode dec(.planes(packed_word),.nibbles(coeff));
    // One 256-bit packed value for each output column.
    reg [255:0] row_acc[0:7];
    reg [255:0] acc_work; // Local read-modify-write register for one output element.
    reg [255:0] out_word; // Frozen while the output byte stream stalls.
    wire [255:0] out_planes;
    bitslice_encode enc(.nibbles(out_word),.planes(out_planes));
    reg [5:0] byte_q; // 0..31 for packed word; 0..15 seed_pk; 0..23 seed_sk.
    // Nine bits cover the largest physical logical array (464 entries).
    reg [8:0] scrub_addr;
    // Addressing is row-major for full C and upper-triangular for compact C.
    function automatic [5:0] caddr(input [2:0] i,j);
        integer ii,jj;
        begin
            ii=int'(i); jj=int'(j);
            if(TRIANGULAR!=0) caddr=6'(ii*8-ii*(ii-1)/2+jj-ii);
            else caddr=6'(ii*8+jj);
        end
    endfunction
    // Round-1 O encoding: even nibble is low, odd nibble is high.
    function automatic [3:0] oscalar(input [5:0] r,input [2:0] c);
        oscalar=oil[4*(8*int'(r)+int'(c))+:4];
    endfunction
    // Secret expansion uses two Keccak permutations; result is 16+232 bytes.
    wire hash_done,hash_busy;
    wire [1983:0] expanded;
    shake256_seed hash(.clk(clk),.rst(rst),.start(state==SHAKE_START),
        .seed(seed_q),.busy(hash_busy),.done(hash_done),.expanded(expanded));
    // AES's numerical counter is big-endian on the byte stream. Since byte
    // zero is LSB in RTL, explicitly place counter bytes at the end of block.
    wire [12:0] counter=use_p2?p2_ctr:p1_ctr;
    wire [127:0] aes_input={counter[7:0],3'b000,counter[12:8],112'b0};
    wire aes_done,aes_busy;
    wire [127:0] aes_output;
    aes128 aes(.clk(clk),.rst(rst),.start(state==AES_START),
        .key(seed_pk),.block_in(aes_input),.busy(aes_busy),
        .done(aes_done),.block_out(aes_output));

    // One C memory read/write port: explicit synchronous read and no bulk
    // reset on the array. Scrubbing writes one packed word per clock.
    reg [255:0] c_mem[0:ACC_DEPTH-1];
    reg [255:0] c_rd;
    always @(posedge clk) if(!rst) begin
        if(state==SCRUB && int'(scrub_addr)<ACC_DEPTH)
            c_mem[scrub_addr[5:0]]<=0;
        else if(state==C_WRITE) c_mem[caddr(i_q,j_q)]<=acc_work;
        if(state==C_READ || state==OUT_READ) c_rd<=c_mem[caddr(i_q,j_q)];
        else if(state==OUT_SYM_READ) c_rd<=c_mem[caddr(j_q,i_q)];
        else if(state==SCRUB) c_rd<=0;
    end

    // Only the baseline elaborates this full P1*O scratch memory. One word
    // per address, 464 words. Stream mode has no full intermediate array.
    wire [255:0] b_rd;
    generate if((STREAM_ROWS==0)) begin: baseline_memory
        reg [255:0] mem[0:463];
        reg [255:0] rd;
        wire [8:0] addr=9'(8*int'(row_q)+int'(b_col));
        always @(posedge clk) if(!rst) begin
            if(state==SCRUB) mem[scrub_addr]<=0;
            else if(state==STORE_B) mem[addr]<=row_acc[b_col];
            if(state==LOAD_B) rd<=mem[addr];
            else if(state==SCRUB) rd<=0;
        end
        assign b_rd=rd;
    end else begin: streaming_no_matrix
        assign b_rd=256'b0;
    end endgenerate

    // Reuse the first MM1 vector ALU for MM2: no overlapping execution
    // is presumed. Additional column ALUs are disabled by the state machine
    // during MM2. A second triangular term takes another chunk sweep.
    wire [W-1:0] mac_y[0:COLS-1];
    genvar g;
    generate for(g=0;g<COLS;g=g+1) begin: alu
        wire [2:0] col_sel=3'(int'(col_group)+g);
        wire [3:0] scalar_mm1=oscalar(col_q,col_sel);
        wire [W-1:0] p_mm1=coeff[4*int'(lane_q)+:W];
        wire [W-1:0] a_mm1=row_acc[col_sel][4*int'(lane_q)+:W];
        wire [3:0] scalar;
        wire [W-1:0] p,a;
        if(g==0) begin: shared_mm2
            // Second term swaps the two oil-column indices but accumulates
            // into the same triangular address (not the lower triangle).
            assign scalar=(state==C_MAC)?
                oscalar(row_q,second_term?j_q:i_q):scalar_mm1;
            assign p=(state==C_MAC)?
                row_acc[second_term?i_q:j_q][4*int'(lane_q)+:W]:p_mm1;
            assign a=(state==C_MAC)?acc_work[4*int'(lane_q)+:W]:a_mm1;
        end else begin: mm1_only
            assign scalar=scalar_mm1; assign p=p_mm1; assign a=a_mm1;
        end
        gf16_vector_mac #(.LANES(LANES),.SHARED(SHARED),.FUSED(FUSED))
            mac(.s(scalar),.p(p),.acc(a),.y(mac_y[g]));
    end endgenerate

    // Accept a request only after abort/reset or completion scrub is finished.
    assign ready=(state==IDLE);
    // Only serialization states expose bytes; compute states never leak partial output.
    assign out_valid=(state==PK_SEED || state==PK_WORD || state==SK);
    // Tag the private seed independently of byte value.
    assign out_secret=(state==SK);
    // The final byte is fixed by the public format; stable during a stall.
    assign out_last=(state==SK && byte_q==23);
    // Byte index advances only after handshake, making all output signals
    // stable across arbitrary downstream stalls.
    always @* begin
        out_data=0;
        case(state)
            PK_SEED: out_data=seed_pk[8*int'(byte_q)+:8];
            PK_WORD: out_data=out_planes[8*int'(byte_q)+:8];
            SK: out_data=seed_q[8*int'(byte_q)+:8];
            default: out_data=0;
        endcase
    end
    integer x;
    always @(posedge clk) begin
        if(rst) begin
            // Abort outstanding work and scrub memories after reset release.
            state<=SCRUB; finishing<=0; scrub_addr<=0; done<=0;
            seed_q<=0; seed_pk<=0; oil<=0; row_q<=0; col_q<=0;
            b_col<=0; col_group<=0; lane_q<=0; i_q<=0; j_q<=0;
            second_term<=0; p1_ctr<=0; p2_ctr<=3422;
            use_p2<=0; half_q<=0; half_word<=0; packed_word<=0;
            acc_work<=0; out_word<=0; byte_q<=0;
            cycles<=0; aes_cycles<=0; mm1_cycles<=0; mm2_cycles<=0; stall_cycles<=0;
            for(x=0;x<8;x=x+1) row_acc[x]<=0;
        end else begin
            done<=0;
            // Count from the clock after seed acceptance through the final
            // output handshake. Scrub latency is separate (ready/done).
            if(state!=IDLE && state!=SCRUB) cycles<=cycles+1;
            if(state==AES_START || state==AES_WAIT) aes_cycles<=aes_cycles+1;
            if(state==MM1) mm1_cycles<=mm1_cycles+1;
            if(state==C_READ || state==C_CAPTURE || state==C_MAC || state==C_WRITE)
                mm2_cycles<=mm2_cycles+1;
            if(out_valid && !out_ready) stall_cycles<=stall_cycles+1;
            case(state)
                SCRUB: begin
                    // Zero secret-bearing register storage while clearing RAMs.
                    seed_q<=0; seed_pk<=0; oil<=0; half_word<=0; packed_word<=0;
                    acc_work<=0; out_word<=0;
                    for(x=0;x<8;x=x+1) row_acc[x]<=0;
                    if(int'(scrub_addr)==((STREAM_ROWS!=0)?ACC_DEPTH-1:463)) begin
                        scrub_addr<=0; state<=IDLE;
                        done<=finishing; finishing<=0;
                    end else scrub_addr<=scrub_addr+1'b1;
                end
                // An accepted start owns the engine until final scrub; no queued request.
                IDLE: if(start) begin
                    seed_q<=seed; cycles<=0; aes_cycles<=0; mm1_cycles<=0;
                    mm2_cycles<=0; stall_cycles<=0; state<=SHAKE_START;
                end
                SHAKE_START: state<=SHAKE_WAIT; // pulse start exactly once
                // Capture only the complete 248-byte expansion, then reset public counters.
                SHAKE_WAIT: if(hash_done) begin
                    seed_pk<=expanded[127:0]; oil<=expanded[1983:128];
                    row_q<=0; col_q<=0; b_col<=0; col_group<=0; lane_q<=0;
                    p1_ctr<=0; p2_ctr<=3422; use_p2<=0; half_q<=0;
                    state<=AES_START;
                end
                AES_START: state<=AES_WAIT; // issue one counter block
                AES_WAIT: if(aes_done) begin
                    // Advance a counter only after its matching AES result.
                    if(use_p2) p2_ctr<=p2_ctr+1'b1;
                    else p1_ctr<=p1_ctr+1'b1;
                    if(!half_q) begin
                        half_word<=aes_output; half_q<=1;
                        state<=AES_START; // second half of same packed word
                    end else begin
                        packed_word<={aes_output,half_word}; half_q<=0;
                        lane_q<=0; col_group<=0;
                        state<=use_p2?P2_ADD:MM1;
                    end
                end
                MM1: begin
                    // For one P1[r,c], accumulate into COLS output columns,
                    // with LANES polynomial nibbles per cycle. The AES word
                    // remains held until every lane and column has consumed it.
                    for(x=0;x<COLS;x=x+1)
                        row_acc[int'(col_group)+x][4*int'(lane_q)+:W]<=mac_y[x];
                    // A full polynomial chunk sweep ends at lane 64, never wraps into another field.
                    if(int'(lane_q)+LANES==64) begin
                        lane_q<=0;
                        // Every matrix output column has now consumed this coefficient.
                        if(int'(col_group)+COLS==8) begin
                            col_group<=0;
                            // The final triangular source column marks the row boundary.
                            if(col_q==57) begin
                                b_col<=0;
                                if(STREAM_ROWS!=0) begin
                                    use_p2<=1; state<=AES_START;
                                end else state<=STORE_B;
                            end else begin
                                col_q<=col_q+1'b1; state<=AES_START;
                            end
                        end else col_group<=3'(int'(col_group)+COLS);
                    end else lane_q<=6'(int'(lane_q)+LANES);
                end
                STORE_B: begin
                    // Baseline retains P1*O until the complete P1 stream ends.
                    // Physical memory writes the current row one column/clock.
                    if(b_col==7) begin
                        b_col<=0;
                        for(x=0;x<8;x=x+1) row_acc[x]<=0;
                        if(row_q==57) begin row_q<=0; state<=LOAD_B; end
                        else begin
                            row_q<=row_q+1'b1; col_q<=row_q+1'b1;
                            state<=AES_START;
                        end
                    end else b_col<=b_col+1'b1;
                end
                LOAD_B: state<=LOAD_CAPTURE; // wait one synchronous RAM read
                // Synchronous data is valid here, not in the preceding request state.
                LOAD_CAPTURE: begin
                    row_acc[b_col]<=b_rd; // restore the saved P1*O coefficient
                    if(b_col==7) begin b_col<=0; use_p2<=1; state<=AES_START; end
                    else begin b_col<=b_col+1'b1; state<=LOAD_B; end
                end
                P2_ADD: begin
                    // Field addition is bitwise XOR across the packed word.
                    row_acc[b_col]<=row_acc[b_col]^coeff;
                    if(b_col==7) begin
                        i_q<=0; j_q<=0; second_term<=0; state<=C_READ;
                    end else begin b_col<=b_col+1'b1; state<=AES_START; end
                end
                C_READ: state<=C_CAPTURE; // request C[i,j] before use
                // Freeze the old C value in a local register for all product chunks.
                C_CAPTURE: begin
                    acc_work<=c_rd; lane_q<=0; second_term<=0; state<=C_MAC;
                end
                C_MAC: begin
                    // Only one packed accumulator is live in the datapath.
                    // Each chunk uses a disjoint nibble range. Do not execute
                    // a second diagonal term: it must NEVER be executed.
                    acc_work[4*int'(lane_q)+:W]<=mac_y[0];
                    // A full polynomial chunk sweep ends at lane 64, never wraps into another field.
                    if(int'(lane_q)+LANES==64) begin
                        lane_q<=0;
                        if((TRIANGULAR!=0) && i_q!=j_q && !second_term)
                            second_term<=1; // accumulate transposed term too
                        else state<=C_WRITE;
                    end else lane_q<=6'(int'(lane_q)+LANES);
                end
                C_WRITE: begin
                    // Commit only after every chunk and required term is done.
                    if(j_q==7) begin
                        if(i_q==7) begin
                            // All accumulator pairs have consumed this row.
                            for(x=0;x<8;x=x+1) row_acc[x]<=0;
                            b_col<=0;
                            if(row_q==57) begin
                                i_q<=0; j_q<=0; byte_q<=0; state<=PK_SEED;
                            end else begin
                                row_q<=row_q+1'b1;
                                if(STREAM_ROWS!=0) begin
                                    col_q<=row_q+1'b1; use_p2<=0; state<=AES_START;
                                end else state<=LOAD_B;
                            end
                        end else begin
                            i_q<=i_q+1'b1;
                            j_q<=(TRIANGULAR!=0)?i_q+1'b1:3'b0;
                            state<=C_READ;
                        end
                    end else begin j_q<=j_q+1'b1; state<=C_READ; end
                end
                // This state implies valid=1: out_ready is sufficient to handshake.
                // Emit the 16-byte public seed before reading the first compact word.
                PK_SEED: if(out_ready) begin
                    if(byte_q==15) begin byte_q<=0; state<=OUT_READ; end
                    else byte_q<=byte_q+1'b1;
                end
                OUT_READ: state<=OUT_CAPTURE; // synchronous read of upper entry
                // Capture a packed triangular entry; full baseline requires mirror XOR.
                OUT_CAPTURE: begin
                    out_word<=c_rd;
                    if((TRIANGULAR==0) && i_q!=j_q) state<=OUT_SYM_READ;
                    else state<=PK_WORD;
                end
                // Baseline-only read of lower triangle. No such storage in compact mode.
                OUT_SYM_READ: state<=OUT_SYM_CAPTURE;
                OUT_SYM_CAPTURE: begin
                    // Upper(C) preserves diagonal; XOR lower entry only for i<j.
                    out_word<=out_word^c_rd; state<=PK_WORD;
                end
                // Emit 32 encoded bytes per pair in the exact row-major upper order.
                PK_WORD: if(out_ready) begin
                    if(byte_q==31) begin
                        byte_q<=0;
                        if(j_q==7) begin
                            if(i_q==7) state<=SK;
                            else begin i_q<=i_q+1'b1; j_q<=i_q+1'b1; state<=OUT_READ; end
                        end else begin j_q<=j_q+1'b1; state<=OUT_READ; end
                    end else byte_q<=byte_q+1'b1;
                end
                // Finally serialize the unchanged compact secret key. Do not erase it early.
                SK: if(out_ready) begin
                    if(byte_q==23) begin
                        finishing<=1; scrub_addr<=0; state<=SCRUB;
                    end else byte_q<=byte_q+1'b1;
                end
                // An invalid state fails closed into scrub, without asserting completion.
                default: begin state<=SCRUB; finishing<=0; scrub_addr<=0; end
            endcase
        end
    end

    // These simulation checks reject unsupported geometry; no hidden padding
    // or dropped tail lanes. The build scripts validate parameters as well.
    // synthesis translate_off
    initial begin
        if(LANES<1 || LANES>64 || 64%LANES!=0) $fatal(1,"LANES must divide 64");
        if(COLS<1 || COLS>8 || 8%COLS!=0) $fatal(1,"COLS must divide 8");
        if(SHARED<0 || SHARED>1 || FUSED<0 || FUSED>1 ||
           STREAM_ROWS<0 || STREAM_ROWS>1 || TRIANGULAR<0 || TRIANGULAR>1)
            $fatal(1,"Boolean parameters must be 0 or 1");
    end
    // synthesis translate_on
endmodule
