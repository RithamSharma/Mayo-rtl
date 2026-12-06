`timescale 1ns/1ps
// GUI-friendly behavioral test: first official Round-1 known-answer vector.
// This is a smoke test; the C++ Verilator suite performs the full regression.
module gui_kat_tb;
    reg clk=0; always #5 clk=~clk;
    reg rst=1,start=0,out_ready=1;
    reg [191:0] seed=192'h0348b1cc251ad82fdd1a6bdbe4106d0caa9476b0a035997c;
    wire ready,out_valid,out_secret,out_last,done;
    wire [7:0] out_data;
    wire [31:0] cycles,aes_cycles,mm1_cycles,mm2_cycles,stall_cycles,producer_stall_cycles;
    localparam [9535:0] EXPECTED=9536'h0348b1cc251ad82fdd1a6bdbe4106d0caa9476b0a035997c3ad6ea083d71678e054bd88c7ececf0381cd5851f3c1864b33540ae97979c1cd36fb1f6f75835841cdd8f3ac27fb5c01c41b160cc614e9584353a16c5aeebcd5985fd0e27b84b816671c18caaecf93c31a7e008454e1740913fc023a2f6ed3e86c742f520d6cb8e1108817020a6d7efd74728edab6d46a965831e79db056790de31f430dfd3a8c380db4f885d2b2085cde9f13a15b26a9609edd6e05ae2f9c5cd2801800df16b359f2148039b128fc7c18867beeca5223557d61f62771285b579df3195c7ba62c25e5d7ad9189e402edb3f7f76cb47a8506f9dceb34a527c60150b61c5892ba3cd09842f50da36aecae83cbe8232a5b26b3b00fe69ac33ba9c3571dae4316b74263f57a4cda75fb10e5c24719aff1ab55b7a00d8d04eb555fdd35647fd89073fea349da4858152c5c3ff2e94d0457e334bfe19627a5af611c6fee762f997e6c28b063128aa6584479e49bc0ca506a34d439885e7d9e281d2636372a0b3e3d049ecc66f4683c8e9253975e88b3af5e95793c96d48080708a1c4c4a9e736d8ff555ccf9bf3919171b45a75a4b1841df06209a54d468c495e610eb31820a516bec17cd5f04d7869b64f04df1689bc61940fc4784646e8a37c038d5f274aced23774dba07a1ff9e1a9e37dcf28c236a08e926f547b4f4d7420f1cfea06313c9bee2b303bdac6a66d993705ef4b2d9944bcfd7aa60088309d39584b9fa83b624c3f42859c331d2b1706b611f1f39bf384f6bc5b51ef0d42e56ab320a84c9b59ceca26ae03d0a9fc18a6df950235ec1c93a89224b17b3e5fc01c787c7a3e8f7386b80b3160f3b926edda05912c9cae01e3be940e9d49b4cd6e41c36691df14297dfd475728d058967e88c9ede80750935da05ba4b3a610771232945bda85ace87355d1b70253467f9b7217cf62eeab14cc910a12fbf7d8a85c560fda12883d862bb1359bb1fe11647aad2b3a04abf5cb922c43b67b1566a5e4750c3bbe36888d920bc8b61277365becb73ba533054042256e11c166feaa9191762b3e61edc9033c21e489cadcd6cc62e30404c96232ad67819646fe09884c0295084074eeafa6ffc6c7f2f79d7714327b03e61acb0e31d068bd6cd00d0cf6d1c1cc7fa87dfa6c0cc768bd8bf3c866286a6e44e3b79448375610afebd1c8be3a897d46b9a268c8b73af55c456fc708d0f93527858a2df88ecd9683b9580e524af5b4e59ffba69e01dafeb84d74439b39cde58920aa49b2f058040784c62dc72451d6d5d0892254dfbf2ccafa857a327a34c38b6d367104387e3fecdaae71fc87c3279fb04f49c495ba6eb89c058f393dd3b3dba4320619551e63452bdf07eac43aff84f7afbd42af9bd7f6575c9aef8b842c217e9a5f00299247ff0235f4315a557c199a85fe333e3d6c35b4dad064a2c7f1f613f285a5e228e2b9b670cb1d873ba2a51423e0b61cae875e70e067b6b596f67dce399a7664d4d7e2831683bd20274b3f5bdd67729c60e8ae5cbd0550a28eaaf4cb1d530414f243ecaf4ff82cf5e58ee79216ad9acbb1e4927d72662a21b1df81de2f58ddf15e0d7aef46cffedf524391bfc58d74a0b5a7a55407013248c91dcef29e09963ed4c2986511cad99fafc635a1706020f567560afef901cdc1e42615b;
    mayo_keygen_fast_top dut(.*);
    integer count=0;
    initial begin
        repeat(2) @(negedge clk);rst=0;
        wait(ready);@(negedge clk);start=1;
        @(negedge clk);start=0;
        wait(done);
        if(count!=1192 || cycles!=4093) $fatal(1,"unexpected count/latency");
        $display("PASS official KAT, %0d bytes, %0d cycles",count,cycles);
        $finish;
    end
    always @(posedge clk) if(!rst&&out_valid&&out_ready) begin
        if(out_data!==EXPECTED[8*count+:8]||out_secret!==(count>=1168)||out_last!==(count==1191))
            $fatal(1,"byte %0d mismatch",count);
        count<=count+1;
    end
    initial begin #1000000; $fatal(1,"timeout");end
endmodule
