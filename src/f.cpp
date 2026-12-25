// Erdos #415: order patterns of phi(m+1..m+k). usage: f N K
#include <bits/stdc++.h>
#include <omp.h>
using namespace std; typedef uint64_t u64;
int main(int argc,char**argv){
  u64 N=strtoull(argv[1],0,10); int K=atoi(argv[2]);
  vector<uint32_t> pr; { u64 L=sqrt((double)N)+10; vector<bool>c(L+1); for(u64 i=2;i<=L;i++) if(!c[i]){pr.push_back(i); for(u64 j=i*i;j<=L;j+=i)c[j]=1;} }
  vector<u64> fac(K+1,1); for(int k=1;k<=K;k++) fac[k]=fac[k-1]*k;
  vector<vector<u64>> cnt(K+1), fst(K+1); for(int k=2;k<=K;k++){cnt[k].assign(fac[k],0); fst[k].assign(fac[k],~0ULL);}
  const u64 S=1<<18;
  #pragma omp parallel
  {
    vector<vector<u64>> c(K+1), f(K+1); for(int k=2;k<=K;k++){c[k].assign(fac[k],0); f[k].assign(fac[k],~0ULL);}
    vector<u64> ph(S+K), rem(S+K);
    #pragma omp for schedule(dynamic,8) nowait
    for(long long s=0;s<=(long long)((N-1)/S);s++){
      u64 lo=s*S+1, hi=min(N,(u64)(s+1)*S+K-1); size_t L=hi-lo+1;
      for(size_t i=0;i<L;i++){ph[i]=rem[i]=lo+i;}
      for(u64 p:pr){ if(p*p>hi) break; for(u64 x=(lo+p-1)/p*p;x<=hi;x+=p){ size_t i=x-lo; ph[i]-=ph[i]/p; do rem[i]/=p; while(rem[i]%p==0);} }
      for(size_t i=0;i<L;i++) if(rem[i]>1) ph[i]-=ph[i]/rem[i];
      u64 mend=min((u64)(s+1)*S, N); // m+1 ranges lo..mend
      for(u64 a=lo;a<=mend;a++){ const u64* v=&ph[a-lo]; u64 code=0;
        for(int k=2;k<=K;k++){ u64 last=a+k-1; if(last>N) break; u64 x=v[k-1]; int r=0; bool tie=false; for(int j=0;j<k-1;j++){ r+=v[j]<x; tie|=v[j]==x; } if(tie) break;
          code=code*k+r; c[k][code]++; if(last<f[k][code]) f[k][code]=last; } }
    }
    #pragma omp critical
    for(int k=2;k<=K;k++) for(u64 i=0;i<fac[k];i++){cnt[k][i]+=c[k][i]; fst[k][i]=min(fst[k][i],f[k][i]);}
  }
  auto pat=[&](int k,u64 code){ // ranks of values, 1..k
    vector<int> d(k,0); for(int j=k;j>=2;j--){d[j-1]=code%j; code/=j;} vector<int> ord; for(int j=0;j<k;j++){ for(int&o:ord) if(o>=d[j]) o++; ord.push_back(d[j]); } string s; for(int o:ord) s+=to_string(o+1)+(&o==&ord.back()?"":" "); return s; };
  for(int k=2;k<=K;k++){ u64 miss=0,lastc=0,lastf=0,maxc=0,argmax=0; for(u64 i=0;i<fac[k];i++){ if(fst[k][i]==~0ULL) miss++; else if(fst[k][i]>lastf){lastf=fst[k][i];lastc=i;} if(cnt[k][i]>maxc){maxc=cnt[k][i];argmax=i;} }
    u64 dec=0; u64 inc=0; { u64 cd=0; for(int j=2;j<=k;j++) cd=cd*j+0; dec=cd; u64 ci=0; for(int j=2;j<=k;j++) ci=ci*j+(j-1); inc=ci; }
    printf("k=%d missing=%llu/%llu last_first=%llu last_pattern=[%s] most=[%s] %llu inc=%llu dec=%llu dec_first=%llu\n",k,(unsigned long long)miss,(unsigned long long)fac[k],(unsigned long long)lastf,pat(k,lastc).c_str(),pat(k,argmax).c_str(),(unsigned long long)maxc,(unsigned long long)cnt[k][inc],(unsigned long long)cnt[k][dec],(unsigned long long)(fst[k][dec]==~0ULL?0:fst[k][dec]));
    if(miss && miss<=60) for(u64 i=0;i<fac[k];i++) if(fst[k][i]==~0ULL) printf("   missing [%s]\n",pat(k,i).c_str());
  }
}
