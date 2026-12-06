// Test-only deterministic entropy injection. Compile against pinned upstream.
// Do NOT link this randombytes function into a deployed cryptographic library.
#include <stdio.h>
#include <string.h>
#include <mayo.h>
static unsigned char fixed_seed[24];
int randombytes(unsigned char *out, unsigned long long n) {
    if(n!=24) return -1;
    memcpy(out,fixed_seed,24);
    return 0;
}
int main(int argc,char **argv) {
    unsigned char pk[1168],sk[24];
    if(argc!=2 || strlen(argv[1])!=48) return 2;
    for(int i=0;i<24;i++){
        unsigned v;
        if(sscanf(argv[1]+2*i,"%2x",&v)!=1) return 3;
        fixed_seed[i]=(unsigned char)v;
    }
    if(mayo_keypair_compact(&MAYO_1,pk,sk)!=0) return 4;
    for(int i=0;i<1168;i++) printf("%02x",pk[i]);
    for(int i=0;i<24;i++) printf("%02x",sk[i]);
    puts("");
    return 0;
}
