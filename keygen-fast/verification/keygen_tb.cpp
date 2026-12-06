// Cycle-accurate driver for the seed-injected RTL. All output bytes are checked
// against the pinned C implementation or official KAT keys, not RTL models.
#include "Vmayo_keygen_fast_top.h"
#include "verilated.h"
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
using namespace std;
static void tick(Vmayo_keygen_fast_top &d){
    d.clk=0; d.eval(); d.clk=1; d.eval(); d.clk=0; d.eval();
}
static vector<unsigned> bytes(const string &s){
    vector<unsigned> v;
    for(size_t i=0;i<s.size();i+=2) v.push_back(stoul(s.substr(i,2),nullptr,16));
    return v;
}
static void wait_ready(Vmayo_keygen_fast_top &d){
    for(unsigned t=0;t<1000;t++){ if(d.ready)return; tick(d); }
    throw runtime_error("ready timeout after scrub");
}
static void launch(Vmayo_keygen_fast_top &d,const vector<unsigned>& seed){
    for(unsigned i=0;i<6;i++)d.seed[i]=0;
    for(unsigned i=0;i<24;i++)d.seed[i/4]|=seed[i]<<(8*(i%4));
    d.start=1;tick(d);d.start=0;
}
int main(int argc,char** argv){
    Verilated::commandArgs(argc,argv);
    if(argc<3){cerr<<"usage: executable vectors.txt maxcases [stall]\n";return 2;}
    Vmayo_keygen_fast_top d;
    d.rst=1; d.start=0; d.out_ready=0; tick(d);d.rst=0;wait_ready(d);
    // Interrupt SHAKE, oil load, key schedule, MM1/MM2, serializer, and
    // (for the fast configuration) post-output scrub. Slower variants may
    // still be in compute during later abort points. No stale output escapes.
    for(unsigned cut: {10u,90u,120u,150u,220u,500u,3000u,4100u}){
        launch(d,vector<unsigned>(24,0xa5));
        d.out_ready=1;
        for(unsigned t=0;t<cut&&!d.done;t++)tick(d);
        d.rst=1;tick(d);d.rst=0;wait_ready(d);
        if(d.out_valid||d.done) throw runtime_error("aborted transaction escaped");
    }
    ifstream f(argv[1]);string seed,expected,label; unsigned cases=0;
    unsigned maxcases=stoul(argv[2]); bool stalls=argc>3;
    uint32_t rng=0x1259faba;
    cout<<"case,cycles,aes_cycles,mm1_cycles,mm2_cycles,stalls,done_cycles,producer_stall_cycles\n";
    while(cases<maxcases && f>>seed>>expected>>label){
        auto sb=bytes(seed);auto ex=bytes(expected);
        launch(d,sb);
        unsigned seen=0,t=0; bool done=false,held=false;unsigned hold_data=0,hold_sec=0,hold_last=0;
        for(;t<2000000;t++){
            rng^=rng<<13; rng^=rng>>17; rng^=rng<<5;
            d.out_ready=!stalls||((rng&3)!=0 && (t%127)<102);d.eval();
            if(held && (!d.out_valid||d.out_data!=hold_data||d.out_secret!=hold_sec||d.out_last!=hold_last))
                throw runtime_error("output changed during stall");
            held=d.out_valid&&!d.out_ready;
            hold_data=d.out_data;hold_sec=d.out_secret;hold_last=d.out_last;
            if(d.out_valid&&d.out_ready){
                if(seen>=ex.size()||d.out_data!=ex[seen]||d.out_secret!=(seen>=1168)||d.out_last!=(seen==1191)){
                    cerr<<label<<" mismatch at byte "<<seen<<" expected "<<(seen<ex.size()?ex[seen]:999)<<" got "<<unsigned(d.out_data)<<" cycle "<<t<<"\n";
                    return 1;
                }
                seen++;
            }
            tick(d);
            if(d.done){done=true;break;}
        }
        if(!done||seen!=1192||!d.ready)throw runtime_error("incomplete transaction");
        cout<<label<<","<<d.cycles<<","<<d.aes_cycles<<","<<d.mm1_cycles<<","<<d.mm2_cycles<<","<<d.stall_cycles<<","<<t+1<<","<<d.producer_stall_cycles<<"\n";
        cases++;
    }
    if(!cases)throw runtime_error("no vectors loaded");
    cerr<<"PASS "<<cases<<" byte-exact transactions, 8 reset-abort points/recovery"<<(stalls?", randomized backpressure":"")<<"\n";
    return 0;
}
