// Independent check: linear sieve for phi up to 10^9, patterns coded as pairwise-comparison bitmasks.
#include <bits/stdc++.h>
using namespace std;
int main(){
  const uint32_t N=1000000000;
  vector<uint32_t> ph(N+1,0), pr; pr.reserve(51000000); ph[1]=1;
  for(uint32_t i=2;i<=N;i++){ if(!ph[i]){ph[i]=i-1;pr.push_back(i);} for(uint32_t p:pr){ uint64_t x=(uint64_t)p*i; if(x>N) break; if(i%p==0){ph[x]=ph[i]*p;break;} ph[x]=ph[i]*(p-1);} }
  for(int k=2;k<=5;k++){
    int pairs=k*(k-1)/2, fact=1; for(int j=2;j<=k;j++) fact*=j;
    vector<uint32_t> first(1<<pairs,0); int got=0; uint32_t last=0;
    for(uint32_t m1=1;m1+k-1<=N;m1++){ uint32_t mask=0; int b=0; bool tie=false;
      for(int i=0;i<k&&!tie;i++) for(int j=i+1;j<k;j++,b++){ uint32_t x=ph[m1+i],y=ph[m1+j]; if(x==y){tie=true;break;} mask|=(uint32_t)(x<y)<<b; }
      if(!tie && !first[mask]){ first[mask]=m1+k-1; got++; last=m1+k-1; } }
    printf("k=%d present=%d/%d last_first=%u dec_first=%u inc_first=%u\n",k,got,fact,last,first[0],first[(1<<pairs)-1]);
  }
}
