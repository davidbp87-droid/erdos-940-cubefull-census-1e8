// Exact census: positive integers <= 10^8 that are a sum of at most three
// positive cube-full integers (p|n => p^3|n; 1 is cube-full).
// Method 1: pair-sum bitset P = F+F; triple bitset = OR over f in F of (P<<f);
// representable = F | P | triple. Bit n of the bitset is integer n.
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#define N 100000000ULL
#define WORDS ((N+64)/64)
static uint64_t F[100000]; static int nF=0;
static int primes_small[1000]; static int nps=0;
static void genF(int start, uint64_t prod){
  F[nF++]=prod;
  for(int i=start;i<nps;i++){
    uint64_t p=primes_small[i];
    __uint128_t v=(__uint128_t)prod*p*p*p;
    if(v>N) break;
    while(v<=N){
      genF(i+1,(uint64_t)v);
      v*=p;
    }
  }
}
static int cmp64(const void*a,const void*b){uint64_t x=*(uint64_t*)a,y=*(uint64_t*)b;return x<y?-1:x>y;}
static uint64_t thresholds[]={100000ULL,1000000ULL,10000000ULL,100000000ULL};
int main(void){
  // primes up to 464 = floor(N^(1/3))
  char sieve[465]; memset(sieve,1,sizeof sieve); sieve[0]=sieve[1]=0;
  for(int i=2;i*i<465;i++) if(sieve[i]) for(int j=i*i;j<465;j+=i) sieve[j]=0;
  for(int i=2;i<465;i++) if(sieve[i]) primes_small[nps++]=i;
  genF(0,1);
  qsort(F,nF,8,cmp64);
  printf("cube_full_count_le_1e8=%d\n",nF);
  FILE *ff=fopen("data/cube_full_list.txt","w");
  for(int i=0;i<nF;i++) fprintf(ff,"%llu\n",(unsigned long long)F[i]);
  fclose(ff);
  uint64_t *pair=calloc(WORDS,8), *res=calloc(WORDS,8);
  if(!pair||!res){fprintf(stderr,"alloc fail\n");return 1;}
  for(int i=0;i<nF;i++){
    res[F[i]>>6]|=1ULL<<(F[i]&63);
    for(int j=i;j<nF;j++){
      uint64_t s=F[i]+F[j];
      if(s>N) break;
      pair[s>>6]|=1ULL<<(s&63);
    }
  }
  for(size_t i=0;i<WORDS;i++) res[i]|=pair[i];
  // triple sums: OR of pair bitset shifted by each f
  for(int i=0;i<nF;i++){
    uint64_t f=F[i];
    size_t ws=f>>6; int bs=f&63;
    if(ws>=WORDS) continue;
    if(bs==0){
      for(size_t w=WORDS-1;w>=ws;w--){res[w]|=pair[w-ws]; if(w==ws)break;}
    }else{
      for(size_t w=WORDS-1;w>ws;w--) res[w]|=(pair[w-ws]<<bs)|(pair[w-ws-1]>>(64-bs));
      res[ws]|=pair[0]<<bs;
    }
  }
  // mask bits > N and bit 0
  res[0]&=~1ULL;
  if(N%64!=63) res[WORDS-1]&=((1ULL<<((N%64)+1))-1);
  FILE *out=fopen("data/counts.csv","w");
  fprintf(out,"threshold,cube_full_count,representable,nonrepresentable,proportion_representable,longest_nonrep_run,run_start,run_end\n");
  for(int t=0;t<4;t++){
    uint64_t T=thresholds[t];
    uint64_t rep=0; int cf=0;
    for(int i=0;i<nF && F[i]<=T;i++) cf++;
    uint64_t run=0,best=0,best_start=0,cur_start=1;
    for(uint64_t n=1;n<=T;n++){
      int bit=(res[n>>6]>>(n&63))&1ULL;
      rep+=bit;
      if(!bit){ if(run==0)cur_start=n; run++; if(run>best){best=run;best_start=cur_start;} }
      else run=0;
    }
    fprintf(out,"%llu,%d,%llu,%llu,%.10f,%llu,%llu,%llu\n",
      (unsigned long long)T,cf,(unsigned long long)rep,(unsigned long long)(T-rep),
      (double)rep/(double)T,(unsigned long long)best,(unsigned long long)best_start,
      (unsigned long long)(best_start+best-1));
    printf("T=%llu cube_full=%d representable=%llu nonrep=%llu prop=%.10f longest_nonrep_run=%llu [%llu,%llu]\n",
      (unsigned long long)T,cf,(unsigned long long)rep,(unsigned long long)(T-rep),
      (double)rep/(double)T,(unsigned long long)best,(unsigned long long)best_start,
      (unsigned long long)(best_start+best-1));
  }
  fclose(out);
  uint64_t fnv=1469598103934665603ULL;
  for(size_t i=0;i<WORDS;i++){uint64_t v=res[i]; for(int k=0;k<8;k++){fnv^=(v>>(8*k))&0xff; fnv*=1099511628211ULL;}}
  printf("fnv1a_result_bitset=%016llx\n",(unsigned long long)fnv);
  return 0;
}
