// Fixed-length SHAKE256 for CompactKeyGen only: 24-byte seed -> 248 bytes.
// Rate = 1088 bits (136 bytes); capacity = 512 bits; suffix = 0x1f.
// State lanes are 64-bit little-endian words at x+5*y (FIPS-202 convention).
module shake256_seed(input wire clk,rst,start,clear, input wire [191:0] seed,
    output reg busy,done, output reg [1983:0] expanded);
    reg [1599:0] st;
    reg [4:0] round_q;
    reg squeezing;
    // Rotation offsets for Rho, indexed by x+5*y.
    function automatic integer rho(input integer i);
        case(i)
        0:rho=0;1:rho=1;2:rho=62;3:rho=28;4:rho=27;
        5:rho=36;6:rho=44;7:rho=6;8:rho=55;9:rho=20;
        10:rho=3;11:rho=10;12:rho=43;13:rho=25;14:rho=39;
        15:rho=41;16:rho=45;17:rho=15;18:rho=21;19:rho=8;
        20:rho=18;21:rho=2;22:rho=61;23:rho=56;24:rho=14;
        default:rho=0;
        endcase
    endfunction
    // Iota round constants, FIPS-202 Keccak-f[1600].
    function automatic [63:0] rc(input [4:0] i);
        case(i)
        0:rc=64'h0000000000000001;1:rc=64'h0000000000008082;
        2:rc=64'h800000000000808a;3:rc=64'h8000000080008000;
        4:rc=64'h000000000000808b;5:rc=64'h0000000080000001;
        6:rc=64'h8000000080008081;7:rc=64'h8000000000008009;
        8:rc=64'h000000000000008a;9:rc=64'h0000000000000088;
        10:rc=64'h0000000080008009;11:rc=64'h000000008000000a;
        12:rc=64'h000000008000808b;13:rc=64'h800000000000008b;
        14:rc=64'h8000000000008089;15:rc=64'h8000000000008003;
        16:rc=64'h8000000000008002;17:rc=64'h8000000000000080;
        18:rc=64'h000000000000800a;19:rc=64'h800000008000000a;
        20:rc=64'h8000000080008081;21:rc=64'h8000000000008080;
        22:rc=64'h0000000080000001;23:rc=64'h8000000080008008;
        default:rc=0;
        endcase
    endfunction
    function automatic [63:0] rol(input [63:0] a,input integer n);
        rol=(n==0)?a:((a<<n)|(a>>(64-n)));
    endfunction
    // Theta mixes columns; Rho rotates lanes; Pi permutes them;
    // Chi supplies nonlinearity; Iota breaks round symmetry.
    function automatic [1599:0] perm_round(input [1599:0] in_s,input [4:0] rid);
        reg [63:0] a[0:24],b[0:24],c[0:4],d[0:4];
        integer x,y,i;
        begin
            for(i=0;i<25;i=i+1) a[i]=in_s[64*i+:64];
            for(x=0;x<5;x=x+1)
                c[x]=a[x]^a[x+5]^a[x+10]^a[x+15]^a[x+20];
            for(x=0;x<5;x=x+1) d[x]=c[(x+4)%5]^rol(c[(x+1)%5],1);
            for(y=0;y<5;y=y+1) for(x=0;x<5;x=x+1) begin
                i=x+5*y;
                b[y+5*((2*x+3*y)%5)]=rol(a[i]^d[x],rho(i));
            end
            for(y=0;y<5;y=y+1) for(x=0;x<5;x=x+1)
                a[x+5*y]=b[x+5*y]^((~b[(x+1)%5+5*y])&b[(x+2)%5+5*y]);
            a[0]=a[0]^rc(rid);
            for(i=0;i<25;i=i+1) perm_round[64*i+:64]=a[i];
        end
    endfunction
    wire [1599:0] next_state=perm_round(st,round_q);
    always @(posedge clk) begin
        if(rst||clear) begin
            st<=0; expanded<=0; round_q<=0; squeezing<=0;
            busy<=0; done<=0;
        end else begin
            done<=0;
            if(start && !busy) begin
                // Absorb 24 bytes, append SHAKE suffix at byte 24, and set
                // the final bit of the rate block. All other bytes are zero.
                st<={512'b0,1'b1,887'b0,8'h1f,seed};
                expanded<=0; round_q<=0; squeezing<=0; busy<=1;
            end else if(busy) begin
                st<=next_state;
                if(round_q==23) begin
                    if(!squeezing) begin
                        expanded[1087:0]<=next_state[1087:0]; // first 136 bytes
                        squeezing<=1; round_q<=0; // permute again without absorb
                    end else begin
                        expanded[1983:1088]<=next_state[895:0]; // remaining 112
                        st<=0; busy<=0; done<=1;
                    end
                end else round_q<=round_q+1'b1;
            end
            // The expansion remains stable while the controller loads the
            // O cache, then clear explicitly erases it. No duplicate 1856-bit
            // expansion register is required in the top-level controller.
        end
    end
endmodule
