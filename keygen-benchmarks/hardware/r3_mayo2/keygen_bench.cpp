// Cycle-accurate test for the original uploaded Round-3, MAYO-2 RTL.
// Clock counts start at the rising edge accepting start. Both outputs ready.
#include "Vmayo_keygen.h"
#include "verilated.h"
#include <fstream>
#include <iostream>
#include <string>
#include <cstdint>
#include <cstdlib>
static void tick(Vmayo_keygen &d) {d.clk=0;d.eval();d.clk=1;d.eval();d.clk=0;d.eval();}
static unsigned byte(const std::string &s, unsigned i) {return std::stoul(s.substr(2*i,2),nullptr,16);}
int main(int argc, char **argv) {
    Verilated::commandArgs(argc,argv);
    std::ifstream in(argv[1]); unsigned max=std::stoul(argv[2]);
    Vmayo_keygen d;
    std::string sk,pk;
    std::cout<<"case,final_byte_cycles,done_cycles,sk_bytes,pk_bytes,kat\n";
    for(unsigned i=0;i<max && in>>sk>>pk;i++) {
        d.rst_n=0;d.start=0;d.secret_key_ready=1;d.public_key_ready=1;tick(d);
        d.rst_n=1;tick(d);
        for(int w=0;w<6;w++)d.entropy_seed[w]=std::stoul(sk.substr((5-w)*8,8),nullptr,16);
        d.start=1;tick(d);d.start=0;d.eval();
        unsigned a=0,b=0,final=0,cycles=0;
        bool ok=true;
        while(!d.done && cycles<200000) {
            if(d.secret_key_valid) {
                if(a>=24||d.secret_key_index!=a||d.secret_key_data!=byte(sk,a))ok=false;
                a++;
            }
            if(d.public_key_valid) {
                if(b>=2928||d.public_key_index!=b||d.public_key_data!=byte(pk,b))ok=false;
                b++;
                if(b==2928)final=cycles+1;
            }
            tick(d);cycles++;
        }
        ok=ok && a==24 && b==2928 && d.done;
        std::cout<<i<<','<<final<<','<<cycles<<','<<a<<','<<b<<','<<(ok?"PASS":"FAIL")<<std::endl;
        if(!ok)return 1;
    }
    d.final();
}
