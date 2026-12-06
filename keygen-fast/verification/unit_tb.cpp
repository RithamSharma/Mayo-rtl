// Independent unit-test oracle: integer bit operations model polynomial coefficients.
#include "Vunit_top.h"
#include "verilated.h"
#include <iostream>
#include <stdexcept>
#include <string>
#include <fstream>
#include <vector>
using namespace std;
static void tick(Vunit_top &d){d.clk=0;d.eval();d.clk=1;d.eval();d.clk=0;d.eval();}
static unsigned mul(unsigned a,unsigned b){
    unsigned p=0; for(unsigned j=0;j<4;j++)if((b>>j)&1)p^=a<<j;
    // Long division from the highest possible degree down to degree four.
    for(int j=6;j>=4;j--)if(p&(1u<<j))p^=0x13u<<(j-4);
    return p;
}
static void check(bool b,const char *s){if(!b)throw runtime_error(s);}
template<class T>static void set_bytes(T &v,const string &hex){
    for(size_t j=0;j<hex.size()/8;j++)v[j]=0;
    for(size_t j=0;j<hex.size()/2;j++)v[j/4]|=stoul(hex.substr(j*2,2),nullptr,16)<<(8*(j%4));
}
template<class T>static void match(const T &v,const string &hex){
    for(size_t j=0;j<hex.size()/2;j++)check(((v[j/4]>>(8*(j%4)))&255)==stoul(hex.substr(j*2,2),nullptr,16),"byte mismatch");
}
int main(int argc,char** argv){
    Vunit_top d;d.rst=1;d.start=0;d.clear=0;d.in_valid=0;d.out_ready=0;tick(d);d.rst=0;
    for(unsigned a=0;a<16;a++)for(unsigned b=0;b<16;b++)for(unsigned c=0;c<16;c++){
        d.a=a;d.b=b;d.c=c;d.eval();unsigned p=mul(a,b),y=p^c;
        check(d.mul==p&&d.y0==y&&d.y1==y&&d.y2==y&&d.y3==y,"GF mismatch");
    }
    cout<<"PASS 256 GF multiplications, 4096 MAC cases per variant\n";
    // Test every position separately; inverse wiring alone could hide paired bugs.
    for(unsigned k=0;k<256;k++){
        for(unsigned j=0;j<8;j++)d.planes[j]=0;
        d.planes[k/32]=1u<<(k%32);d.eval();
        unsigned t=4*(k%64)+k/64;
        for(unsigned j=0;j<8;j++){
            check(d.nibbles[j]==(j==t/32?1u<<(t%32):0),"decode mismatch");
            check(d.roundtrip[j]==d.planes[j],"encode mismatch");
        }
    }
    cout<<"PASS all 256 bitslice positions\n";

    // Known FIPS-197 round-key expansion for 000102...0f.
    set_bytes(d.key,"000102030405060708090a0b0c0d0e0f");
    set_bytes(d.seed,"000102030405060708090a0b0c0d0e0f1011121314151617");
    d.start=1;tick(d);d.start=0;
    for(int t=0;t<12;t++)tick(d);
    check(d.key_ready,"key expansion timeout");
    match(d.keys,"000102030405060708090a0b0c0d0e0fd6aa74fdd2af72fadaa678f1d6ab76feb692cf0b643dbdf1be9bc5006830b3feb6ff744ed2c2c9bf6c590cbf0469bf4147f7f7bc95353e03f96c32bcfd058dfd3caaa3e8a99f9deb50f3af57adf622aa5e390f7df7a69296a7553dc10aa31f6b14f9701ae35fe28c440adf4d4ea9c02647438735a41c65b9e016baf4aebf7ad2549932d1f08557681093ed9cbe2c974e13111d7fe3944a17f307a78b4d2b30c5");
    for(int t=0;t<50;t++)tick(d);
    match(d.expanded,"714951231ff70f18f44ad30645433c0b6204a1ee70640b374020b0af88dce11aadab02fd3d67cfab0e348bb4349bf6fdd8aaf7341c8bde454d4229947055ff3a1490c02dbd543811241e92b6e21d7d33e630d04d5b35a0b8bd018987824dc0cc447f03c17dbe18b1f4fbde6d4f8d3a2f510cf5c9b4df3a972299fcde5ce9f1c47726c9b1184a5feb426fe4f6b03906ebc1c270276ed5dd96751afd1611bfc431afaad460c5a92ea716eb013954e975a8b5d5fe32249b060ce1a564e69f6970b6a3bf4fe7ec69c8d3a445f9c7f74532ece2f97f0946d586072aeb1e968f208e4cc1fffc91535e42d1cc39a654ff28d6d97b5a75d06382aebc");
    cout<<"PASS FIPS-197 round keys and SHAKE256 248-byte oracle (held output)\n";
    check(argc==2,"usage unit vectors");
    ifstream f(argv[1]);string key,plain,cipher;
    unsigned total=0,seedcases=0;
    uint32_t rng=0x1f2a357b;
    // Four batches use distinct keys; all blocks have independent reference outputs.
    while(f>>key){
        unsigned n;f>>n;
        vector<string> p(n),c(n);
        for(unsigned i=0;i<n;i++)f>>p[i]>>c[i];
        d.clear=1;tick(d);d.clear=0;
        set_bytes(d.key,key);d.start=1;tick(d);d.start=0;
        for(int t=0;t<12;t++)tick(d);
        check(d.key_ready,"new keys invalid");
        unsigned sent=0,recv=0;
        for(unsigned t=0;t<10000&&recv<n;t++){
            rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;
            d.in_valid=sent<n && (rng&3)!=0;
            d.out_ready=(rng&12)!=0;
            if(sent<n){set_bytes(d.block_in,p[sent]);d.tag=sent;}
            d.eval();
            if(d.aes_done){
                check(d.out_tag==recv,"pipeline tag/order mismatch");
                match(d.block_out,c[recv]); // checked even throughout a stall
                if(d.out_ready)recv++;
            }
            if(d.in_valid&&d.in_ready)sent++;
            tick(d);
        }
        check(sent==n&&recv==n,"pipeline timeout");
        d.in_valid=0;d.out_ready=1;tick(d);
        check(!d.aes_done,"duplicate output");
        total+=n;seedcases++;
    }
    // Flush an in-flight block; a stale tag must not appear after reset.
    d.in_valid=1;d.out_ready=0;tick(d);d.in_valid=0;d.rst=1;tick(d);d.rst=0;
    for(int t=0;t<20;t++){tick(d);check(!d.aes_done,"reset leaked AES output");}
    cout<<"PASS "<<total<<" AES blocks across "<<seedcases<<" keys with random in/out stalls and reset flush\n";
}
