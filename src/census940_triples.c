// Independent second method: direct enumeration of unordered triples
// f1<=f2<=f3 of positive cube-full integers with sum<=10^8, marking a bitset;
// plus singles and pairs. Prints same threshold counts and FNV-1a hash.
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
    while(v<=N){genF(i+1,(uint64_t)v); v*=p;}
  }
}
static int cmp64(const void*a,const void*b){uint64_t x=*(uint64_t*)a,y=*(uint64_t*)b;return x<y?-1:x>y;}
static uint64_t thresholds[]={100000ULL,1000000ULL,10000000ULL,100000000ULL};
int main(void){
  char sieve[465]; memset(sieve,1,sizeof sieve); sieve[0]=sieve[1]=0;
  for(int i=2;i*i<465;i++) if(sieve[i]) for(int j=i*i;j<465;j+=i) sieve[j]=0;
  for(int i=2;i<465;i++) if(sieve[i]) primes_small[nps++]=i;
  genF(0,1); qsort(F,nF,8,cmp64);
  printf("cube_full_count_le_1e8=%d\n",nF);
  uint64_t *res=calloc(WORDS,8);
  if(!res)return 1;
  uint64_t triples=0;
  for(int i=0;i<nF;i++){
    res[F[i]>>6]|=1ULL<<(F[i]&63);
    for(int j=i;j<nF;j++){
      uint64_t s2=F[i]+F[j];
      if(s2>N) break;
      res[s2>>6]|=1ULL<<(s2&63);
      for(int k=j;k<nF;k++){
        uint64_t s=s2+F[k];
        if(s>N) break;
        triples++;
        res[s>>6]|=1ULL<<(s&63);
      }
    }
  }
  printf("unordered_triples_sum_le_1e8=%llu\n",(unsigned long long)triples);
  res[0]&=~1ULL;
  if(N%64!=63) res[WORDS-1]&=((1ULL<<((N%64)+1))-1);
  for(int t=0;t<4;t++){
    uint64_t T=thresholds[t], rep=0; int cf=0;
    for(int i=0;i<nF && F[i]<=T;i++) cf++;
    uint64_t run=0,best=0,best_start=0,cur_start=1;
    for(uint64_t n=1;n<=T;n++){
      int bit=(res[n>>6]>>(n&63))&1ULL; rep+=bit;
      if(!bit){if(run==0)cur_start=n;run++;if(run>best){best=run;best_start=cur_start;}}
      else run=0;
    }
    printf("T=%llu cube_full=%d representable=%llu nonrep=%llu prop=%.10f longest_nonrep_run=%llu [%llu,%llu]\n",
      (unsigned long long)T,cf,(unsigned long long)rep,(unsigned long long)(T-rep),
      (double)rep/(double)T,(unsigned long long)best,(unsigned long long)best_start,
      (unsigned long long)(best_start+best-1));
  }
  uint64_t fnv=1469598103934665603ULL;
  for(size_t i=0;i<WORDS;i++){uint64_t v=res[i];for(int k=0;k<8;k++){fnv^=(v>>(8*k))&0xff;fnv*=1099511628211ULL;}}
  printf("fnv1a_result_bitset=%016llx\n",(unsigned long long)fnv);
  return 0;
}
