// Same independent MAYO-C KAT expectations; deliberately exercise stalls,
// repeated transactions without resetting RAM, and abort/restart.
#include "Vmayo_keygen.h"
#include "verilated.h"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <cstdint>
#include <stdexcept>
static void tick(Vmayo_keygen &d) { d.clk=0; d.eval(); d.clk=1; d.eval(); d.clk=0; d.eval(); }
static unsigned byte(const std::string &s,unsigned i) {return std::stoul(s.substr(2*i,2),nullptr,16);}
static uint32_t rng=0xdeadbeef;
static uint32_t next(){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
static void reset(Vmayo_keygen &d){d.rst_n=0;d.start=0;tick(d);d.rst_n=1;tick(d);}
static void launch(Vmayo_keygen &d,const std::string &sk) {
    for(int w=0;w<6;w++)d.entropy_seed[w]=std::stoul(sk.substr((5-w)*8,8),nullptr,16);
    d.start=1;tick(d);d.start=0;d.eval();
}
int main(int argc,char **argv){
    Verilated::commandArgs(argc,argv);
    if(argc!=2)return 2;
    std::ifstream in(argv[1]);std::vector<std::pair<std::string,std::string>> v;
    std::string sk,pk;while(in>>sk>>pk)v.emplace_back(sk,pk);
    if(v.size()<10)return 2;
    Vmayo_keygen d;reset(d);
    // Interrupt distinct phases (SHAKE, oil load, P1 accumulation, MM2/emission).
    for(unsigned cut: {3u,100u,1000u,5000u,50000u,90000u,105000u}){
        d.secret_key_ready=1;d.public_key_ready=1;launch(d,v[0].first);
        for(unsigned t=0;t<cut&&!d.done;t++)tick(d);
        reset(d);if(d.public_key_valid||d.secret_key_valid||d.done)return 3;
    }
    std::cout<<"case,cycles,sk_bytes,pk_bytes,random_stalls,reuse_without_reset,result\n";
    for(unsigned i=0;i<10;i++){
        auto &x=v[i];launch(d,x.first);
        unsigned a=0,b=0,cycles=0,stalls=0;
        bool sk_held=false,pk_held=false;
        unsigned held_si=0,held_sd=0,held_pi=0,held_pd=0;
        while(!d.done && cycles<200000){
            d.secret_key_ready=(next()%5)!=0;d.public_key_ready=(next()%4)!=0;d.eval();
            if(sk_held && (!d.secret_key_valid || d.secret_key_index!=held_si || d.secret_key_data!=held_sd))return 4;
            if(pk_held && (!d.public_key_valid || d.public_key_index!=held_pi || d.public_key_data!=held_pd))return 5;
            sk_held=d.secret_key_valid&&!d.secret_key_ready;
            pk_held=d.public_key_valid&&!d.public_key_ready;
            if(sk_held){held_si=d.secret_key_index;held_sd=d.secret_key_data;stalls++;}
            if(pk_held){held_pi=d.public_key_index;held_pd=d.public_key_data;stalls++;}
            if(d.secret_key_valid&&d.secret_key_ready){
                if(a>=24||d.secret_key_index!=a||d.secret_key_data!=byte(x.first,a))return 6;
                a++;
            }
            if(d.public_key_valid&&d.public_key_ready){
                if(b>=2928||d.public_key_index!=b||d.public_key_data!=byte(x.second,b))return 7;
                b++;
            }
            tick(d);cycles++;
        }
        bool ok=d.done&&a==24&&b==2928;
        std::cout<<i<<','<<cycles<<','<<a<<','<<b<<','<<stalls<<",YES,"<<(ok?"PASS":"FAIL")<<std::endl;
        if(!ok)return 8;
        tick(d);
    }
    d.final();
}
