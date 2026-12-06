#include "Vmatrix_test_top.h"
#include "verilated.h"
#include <fstream>
#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <stdexcept>
#include <cstdint>
using namespace std;
static vector<uint8_t> bytes(const string &s){
    vector<uint8_t> v;
    for(size_t i=0;i<s.size();i+=2) v.push_back(stoul(s.substr(i,2),nullptr,16));
    return v;
}
static void tick(Vmatrix_test_top &d){d.clk=0;d.eval();d.clk=1;d.eval();d.clk=0;d.eval();}
static void check(bool b,const string &msg){if(!b)throw runtime_error(msg);}
template<class W> unsigned get_byte(const W &w,int n){return (w[n/4]>>(8*(n%4)))&255;}
int main(int argc,char **argv){
    Verilated::commandArgs(argc,argv);
    ifstream f(argc>1?argv[1]:"verification/matrix_vectors.txt");
    check(bool(f),"missing matrix vectors");
    vector<unsigned> tags;
    for(int r=0;r<58;r++){for(int c=r;c<58;c++) tags.push_back((r<<6)|c);
        for(int j=0;j<8;j++) tags.push_back(4096|(r<<6)|j);}
    string name,oh,ch,bh,ph; mt19937 rng(2026); int cases=0;
    while(f>>name>>oh>>ch>>bh>>ph){
        auto o=bytes(oh),c=bytes(ch),b=bytes(bh),p=bytes(ph);
        Vmatrix_test_top d;
        d.rst=1;d.start=0;d.scrub=0;d.oil_we=0;d.coeff_valid=0;d.p3_req=0;tick(d);d.rst=0;
        for(int r=0;r<58;r++){d.scrub=1;d.scrub_addr=r;tick(d);}
        d.scrub=0;d.oil_we=1;
        for(int r=0;r<58;r++){d.oil_addr=r;d.oil_data=0;
            for(int h=0;h<4;h++)d.oil_data|=uint32_t(o[r*4+h])<<(8*h);
            tick(d);}
        d.oil_we=0;d.start=1;tick(d);d.start=0;
        int k=0,rows=0,cycles=0;bool offered=false;
        while(!d.done){
            check(++cycles<2000000,"matrix timeout");
            if(!offered && k<2175 && rng()%5){offered=true;
                d.coeff_tag=tags[k];
                for(int w=0;w<8;w++){d.coeff_bits[w]=0;
                    for(int h=0;h<4;h++)d.coeff_bits[w]|=uint32_t(c[k*32+w*4+h])<<(8*h);}}
            d.coeff_valid=offered;d.eval();
            if(d.debug_complete){
                check(d.debug_row_index==rows,name+" wrong B row tag");
                for(int h=0;h<256;h++)check(get_byte(d.debug_row,h)==b[rows*256+h],name+" B byte mismatch");
                rows++;
            }
            bool accepted=offered&&d.coeff_ready;tick(d);
            if(accepted){k++;offered=false;}
        }
        check(k==2175&&rows==58,name+" incomplete matrix");
        d.coeff_valid=0;
        int q=0;
        for(int i=0;i<8;i++)for(int j=i;j<8;j++){
            d.p3_i=i;d.p3_j=j;d.p3_req=1;tick(d);d.p3_req=0;
            for(int h=0;h<32;h++)check(get_byte(d.p3_bits,h)==p[q*32+h],name+" P3 byte mismatch");
            q++;
        }
        cout<<"PASS "<<name<<": 58 complete B rows, all 36 P3 words, "<<cycles<<" cycles with input gaps\n";
        cases++;
    }
    check(cases==8,"incorrect case count");
}
