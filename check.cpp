// Exact audit on the ANU collections of unlabelled graphs. No search result is
// imported into the proof. Build without NDEBUG so all checks stay active.
#ifdef NDEBUG
#error "Assertions must be enabled."
#endif
#include <array>
#include <cassert>
#include <fstream>
#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;
using Rows = array<int,9>;
int pop(int x){return __builtin_popcount(x);}
Rows decode(string const& s,int n){
  assert((int)s[0]-63==n && int(s.size())==1+(n*(n-1)/2+5)/6);
  Rows a{}; int k=0;
  for(int j=1;j<n;j++) for(int i=0;i<j;i++,k++)
    if((s[1+k/6]-63) & (32>>(k%6))) a[i]|=1<<j,a[j]|=1<<i;
  return a;
}
int roman(const Rows& a,int n){
  int covered[512]={}, best=n;
  for(int t=1;t<(1<<n);t++){
    int v=__builtin_ctz(t);
    covered[t]=covered[t&(t-1)] | a[v] | (1<<v);
    best=min(best,2*pop(t)+n-pop(covered[t]));
  }
  return best;
}
// Independent search over labels 0,1,2, checking every zero directly.
int labels(const Rows& a,int n){
  int limit=1,best=n;
  for(int i=0;i<n;i++) limit*=3;
  for(int b=0;b<limit;b++){
    int t=b,cost=0; Rows f{};
    for(int i=0;i<n;i++){f[i]=t%3; cost+=f[i]; t/=3;}
    bool ok=true;
    for(int i=0;i<n && ok;i++) if(!f[i]){
      ok=false;
      for(int j=0;j<n;j++) if(f[j]==2 && (a[i]>>j & 1)) ok=true;
    }
    if(ok) best=min(best,cost);
  }
  return best;
}
// For a 2-regular graph, independently read off its cycle lengths.
bool exceptional(Rows const& a,int m,int n){
  int k=pop(m); if(k<3) return false;
  bool empty=true, two=true;
  for(int i=0;i<n;i++) if(m>>i&1){
    empty &= !(a[i]&m); two &= pop(a[i]&m)==2;
  }
  if(empty) return true;
  if(!two) return false;
  int packing=0;
  while(m){
    int comp=m&-m,used=0;
    while(comp!=used){
      int x=__builtin_ctz(comp^used);
      used|=1<<x; comp|=a[x]&m;
    }
    packing+=pop(comp)/3;
    m^=comp;
  }
  return packing==2;
}
// All set partitions, each appearing once in order of first vertex.
void partitionTest(Rows const& a,int n,int r,int pos,vector<int>& blocks,int& tests){
  if(pos<n){
    for(size_t i=0;i<blocks.size();i++){
      blocks[i]|=1<<pos;
      partitionTest(a,n,r,pos+1,blocks,tests);
      blocks[i]^=1<<pos;
    }
    blocks.push_back(1<<pos);
    partitionTest(a,n,r,pos+1,blocks,tests);
    blocks.pop_back();
    return;
  }
  tests++;
  Rows h=a; int bound=n; bool match=true, shape=true, quiet=true, bigCross=false;
  for(int m:blocks){
    int k=pop(m); bound+=min(3,k);
    bool one=true, co=true, five=k==5;
    for(int i=0;i<n;i++)if(m>>i&1){
      h[i]^=m^(1<<i);
      one &= pop(a[i]&m)==1; co &= pop(h[i]&m)==1; five &= pop(a[i]&m)==2;
      if(k==1)match &= pop(a[i])<=1;
      if(k>1 && (a[i]&~m))quiet=false;
      if(k>2 && (a[i]&~m))bigCross=true;
    }
    shape &= k<=2 || one || co || five;
  }
  int deficit=bound-r-roman(h,n);
  assert(deficit>=0);
  assert(!bigCross || deficit>=2);
  assert((deficit==0)==(shape && quiet && match));
  for(int m:blocks)for(int x=0;x<n;x++)if(m>>x&1){
    int pivot=pop(m)+3;
    for(int z:blocks) if(z!=m){
      int t=pop(z&~a[x]); pivot+=t+min(3,t);
    }
    assert(bound-deficit<=pivot);
  }
}
// Maximum number of disjoint edges in an induced subgraph.
int maximumMatching(Rows const &g, int avail) {
 if(!avail) return 0;
 int i=__builtin_ctz(avail);
 avail^=1<<i;
 int best=maximumMatching(g,avail);
 for(int a=g[i]&avail;a;a&=a-1) best=max(best,1+maximumMatching(g,avail^(a&-a)));
 return best;
}
int main(int argc,char** argv){
  bool failure_of_doubled_bound=false;
  assert(argc==2);
  int counts[]={1,1,2,4,11,34,156,1044,12346,274668};
  // Independently enumerate the possible degree-class block sizes.
  int coeff[10]={1};
  for(auto choices : {vector<int>{0,1,2},vector<int>{0,2,4,6,8},
                      vector<int>{0,4,5},vector<int>{0,6},vector<int>{0,8}}){
    int next[10]={};
    for(int j=0;j<=9;j++) for(int x:choices) if(j+x<=9) next[j+x]+=coeff[j];
    copy(next,next+10,coeff);
  }
  cout<<"n  graphs  equality  deficit_one  min_cross_deficit  partitions_checked  local_only_false_positives  first_false_positive_g6  gamma_pair  bound\n";
  for(int n=0;n<=9;n++){
    int total=0,sharp=0,bad=0,near=0,least=999,tests=0; string example="-",pair="-",cap="-";
    auto check=[&](const string& s){
      Rows a=decode(s,n),h=a; map<int,int> blocks;
      for(int i=0;i<n;i++) blocks[pop(a[i])] |=1<<i;
      bool local=true, separated=true;
      int bound=n,loose=0,ex=0;
      for(auto [d,m]:blocks){
        int k=pop(m);
        bound+=min(3,k);
        bool one=true,co=true,five=k==5;
        for(int i=0;i<n;i++) if(m>>i&1){
          h[i]^=m^(1<<i);
          separated &= !(a[i]&~m);
          one &= pop(a[i]&m)==1;
          co &= pop(h[i]&m)==1;
          five &= pop(a[i]&m)==2;
        }
        bool regularSharp=k<=2 || one || co || five;
        local &= regularSharp; loose+=!regularSharp;
        if(!regularSharp&&(exceptional(a,m,n)||exceptional(h,m,n))) ex++;
      }
      int r=roman(a,n),q=roman(h,n);
      if(n<=7) { assert(r==labels(a,n)); assert(q==labels(h,n)); }
      assert(r+q<=bound);
      assert((r+q==bound)==(separated&&local));
      if(!separated){assert(bound-r-q>=2); least=min(least,bound-r-q);}
      assert((bound-r-q==1)==(separated && loose==1 && ex==1));
      near+=bound-r-q==1;
      Rows quotient{}; int mask=0,small=0;
      for(auto [i,S]:blocks) {
         mask|=1<<i; if(pop(S)<=2)small|=1<<i;
         for(auto [j,T]:blocks) if(i!=j)
          for(int k=S;k;k&=k-1) if(a[__builtin_ctz(k)]&T) {quotient[i]|=1<<j;break;}
      }
      Rows large=quotient;
      int deficit=bound-r-q;
      for(int i=0;i<n;i++) if((small>>i)&1) {
        if(quotient[i]&small) assert(i<=deficit+1);
        large[i]&=~small;
      }
      int t=maximumMatching(quotient,mask);
      assert(t<=deficit);
      assert(2*maximumMatching(large,mask)<=deficit);
      assert(2*maximumMatching(quotient,small)<=deficit+1);
      if(deficit<2*t){
        assert(n>=9);
        if(s=="HCQbdis"){
          assert(t==2 && r==5 && q==7 && bound==15);
          failure_of_doubled_bound=true;
        }
      }
      if(n<=7){
        vector<int> parts; partitionTest(a,n,r,0,parts,tests);
      }
      if(local&&r+q<bound){
        if(!bad) example=s,pair=to_string(r)+"+"+to_string(q),cap=to_string(bound);
        bad++;
      }
      total++; sharp+=(r+q==bound);
    };
    if(n<2) check(string(1,char(n+63)));
    else {
      ifstream f(string(argv[1])+"/graph"+to_string(n)+".g6");
      assert(f); string s; while(f>>s) check(s);
    }
    int bell[]={1,1,2,5,15,52,203,877}; if(n<=7)assert(tests==counts[n]*bell[n]);
    assert(total==counts[n]); assert(sharp==coeff[n]);
    cout<<n<<"  "<<total<<"  "<<sharp<<"  "<<near<<"  "<<(least==999?"-":to_string(least))<<"  "<<tests<<"  "<<bad<<"  "<<example<<"  "<<pair<<"  "<<cap<<endl;
  }
  assert(failure_of_doubled_bound);
}
