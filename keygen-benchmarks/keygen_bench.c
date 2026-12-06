// Benchmarks unmodified upstream CompactKeyGen. No deterministic-entropy stub.
// Warm-up and timing samples excluded from the final interoperability check.
#define _GNU_SOURCE
#include <mayo.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <inttypes.h>
#ifndef PARAM_n
#ifdef ENABLE_PARAMS_DYNAMIC
#define PARAM_n(p) ((p)->n)
#define PARAM_m(p) ((p)->m)
#define PARAM_o(p) ((p)->o)
#define PARAM_k(p) ((p)->k)
#define PARAM_cpk_bytes(p) ((p)->cpk_bytes)
#define PARAM_csk_bytes(p) ((p)->csk_bytes)
#define PARAM_sig_bytes(p) ((p)->sig_bytes)
#else
#define PARAM_n(p) PARAM_NAME(n)
#define PARAM_m(p) PARAM_NAME(m)
#define PARAM_o(p) PARAM_NAME(o)
#define PARAM_k(p) PARAM_NAME(k)
#define PARAM_cpk_bytes(p) PARAM_NAME(cpk_bytes)
#define PARAM_csk_bytes(p) PARAM_NAME(csk_bytes)
#define PARAM_sig_bytes(p) PARAM_NAME(sig_bytes)
#endif
#endif
static uint64_t now(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC_RAW,&t);
    return (uint64_t)t.tv_sec*1000000000ull+t.tv_nsec;
}
static int cmp(const void *a,const void *b) {
    uint64_t x=*(const uint64_t*)a,y=*(const uint64_t*)b;
    return (x>y)-(x<y);
}
int main(int argc,char **argv){
    if(argc!=3) return 2;
    const mayo_params_t *p=NULL;
#if defined(BENCH_ROUND1) && !defined(ENABLE_PARAMS_DYNAMIC)
    p=&MAYO_VARIANT;
#endif
#ifdef ENABLE_PARAMS_DYNAMIC
    if(!strcmp(argv[1],"1"))p=&MAYO_1;
    if(!strcmp(argv[1],"2"))p=&MAYO_2;
    if(!strcmp(argv[1],"3"))p=&MAYO_3;
    if(!strcmp(argv[1],"5"))p=&MAYO_5;
    if(!p)return 3;
#endif
    int runs=atoi(argv[2]);if(runs<1)return 4;
    unsigned char *pk=malloc(PARAM_cpk_bytes(p)),*sk=malloc(PARAM_csk_bytes(p));
    uint64_t *t=malloc((size_t)runs*sizeof(*t));if(!pk||!sk||!t)return 5;
    for(int i=0;i<40;i++)if(mayo_keypair_compact(p,pk,sk))return 6;
    uint64_t sum=0;
    for(int i=0;i<runs;i++){
        uint64_t a=now();int rc=mayo_keypair_compact(p,pk,sk);uint64_t b=now();
        if(rc)return 7;t[i]=b-a;sum+=t[i];
    }
    unsigned char msg[32]={0},decoded[32],*sm=malloc(PARAM_sig_bytes(p)+32);
#ifdef BENCH_ROUND1
    unsigned long long smlen=0,mlen=0;
#else
    size_t smlen=0,mlen=0;
#endif
    if(!sm||mayo_sign(p,sm,&smlen,msg,sizeof(msg),sk)||
       mayo_open(p,decoded,&mlen,sm,smlen,pk)||mlen!=sizeof(msg)||memcmp(msg,decoded,mlen))return 8;
    // Change the signed message, and require official verification to reject.
    sm[smlen-1]^=1;
    if(mayo_open(p,decoded,&mlen,sm,smlen,pk)==0)return 9;
    qsort(t,runs,sizeof(*t),cmp);
    printf("%s,%d,%d,%d,%d,%d,%d,%d,%d,%" PRIu64 ",%" PRIu64 ",%" PRIu64 ",%" PRIu64 ",%.2f,PASS\n",
        argv[1],PARAM_n(p),PARAM_m(p),PARAM_o(p),PARAM_k(p),PARAM_cpk_bytes(p),
        PARAM_csk_bytes(p),PARAM_sig_bytes(p),runs,t[0],t[runs/2],t[(runs-1)*95/100],t[runs-1],(double)sum/runs);
    free(t);free(pk);free(sk);free(sm);return 0;
}
