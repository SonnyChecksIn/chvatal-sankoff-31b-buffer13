// Self-contained integer construction and verification for q=28 through 44.
// Input: lines of canonical block followed by the nonnegative law in little-bit order.
#include <algorithm>
#include <array>
#include <climits>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;
using I=int64_t;
using Z=__int128_t;
constexpr I S=100000000000000LL, cap=1LL<<47;
constexpr int H=13, T=52;
void need(bool b){if(!b)throw runtime_error("rejected");}
I ceildiv(I x,int d){return x/d+(x%d>0);}
int pc(int x){return __builtin_popcount((unsigned)x);}
struct Item{uint8_t active,g,h;};
vector<Item> grid[9];
uint64_t rules=0,tight=0;
int q;
I local(const string&w,istream& f){
 int k=w.size();need(k>=1&&k<=8);int n=1<<k;
 auto& tab=grid[k];
 if(tab.empty()){
  for(int c=0;c<n;++c)for(int b=0;b<n;++b){
   int h=0,d=0,mask=0;
   for(int i=0;i<k;++i){
    d-=(c>>i)&1;
    if(d==h)mask|=1<<i;
    d+=(b>>i)&1;
    if(d>h){mask=0;h=d;}
   }
   tab.push_back(Item{uint8_t(mask),uint8_t(h-d),uint8_t(h>0)});
  }
 }
 int earn[256]={};I M=0,N=0,m[256];
 for(int b=0;b<n;++b){
  need(bool(f>>m[b])&&m[b]>=0&&m[b]<=cap);
  M+=m[b];need(M<=cap);N+=pc(b)*m[b];
  int mask=0;
  for(int i=0;i<k;i++)if((b>>i)&1)mask|=1<<(w[i]-'0');
  earn[b]=32*pc(mask);
 }
 need(M>0);
 for(int c=0;c<n;++c){
  I hist[9]={};
  for(int b=0;b<n;++b){
   Item r=tab[n*c+b];hist[r.g]+=m[b]*(earn[r.active]-((q>=37?174:3*min(q,33)+54))*r.h);
  }
  I val=0;
  for(int e=pc(c);e>=0;--e){
   val+=hist[e];need(val<=0);rules++;tight+=(val==0);
  }
 }
 return I((Z(N)*S+M-1)/M);
}
struct Branch{int first,d;};
vector<Branch> tree;
int level[H+2];
struct Options{array<int,8> p,s;};
void run(istream& f,string out){
 tree.reserve(32678822);tree.push_back({0,0});
 for(int j=0;j<H;j++){
  int n=tree.size();level[j+1]=n;
  for(int i=level[j];i<n;i++){
   int d=tree[i].d;tree[i].first=tree.size();
   for(int a=0;a<=d;a++)tree.push_back({0,max(a+1,d)});
  }
 }
 int st=level[H],n=tree.size();need(n-st==27644437);
 vector<I> price(level[9],20*S);
 string w;int laws=0;
 while(f>>w){
  need(w.size()>=1&&w.size()<=8);int t=0;
  for(char c:w){need(c>='0'&&c<='0'+tree[t].d);t=tree[t].first+c-'0';}
  need(price[t]==20*S);price[t]=local(w,f);laws++;
 }
 need(f.eof()&&price[1]<=S);
 cout<<q<<" laws "<<laws<<" inequalities "<<rules<<" equalities "<<tight<<endl;
 vector<Options> op(n-st);
 int word[H]={},mx[H+1]={};
 for(int i=st;i<n;i++){
  auto& a=op[i-st];int pref=0;
  for(int l=0;l<H;l++){
   mx[l+1]=max(mx[l],word[l]+1);
   pref=tree[pref].first+word[l];
   if(l>=8)continue;
   a.p[l]=pref;
   int ren[H]={},id=0,t=0;
   for(int u=l+1;u<H;u++){
    int &v=ren[word[u]];
    if(!v)v=++id;
    t=tree[t].first+v-1;
   }
   a.s[l]=t;
  }
  need(pref==i);
  for(int u=H-1;u>=0;--u){if(++word[u]<=mx[u])break;word[u]=0;}
 }
 vector<I> V(n);I rate=0;
 auto fill=[&](){
  for(int j=st-1;j>=0;j--){
   auto [a,d]=tree[j];I z=(q-d)*V[a+d];
   for(int r=0;r<d;r++)z+=V[a+r];
   V[j]=ceildiv(z,q);
  }
 };
 // A translated Bellman step. No convergence assumption.
 I guess=S/6;
 for(int it=0;it<T;it++){
  fill();
  auto best=[&](int i){
    auto& a=op[i-st];I low=40*S;
    for(int j=0;j<8;j++)low=min(low,price[a.p[j]]+V[a.s[j]]-(j+1)*guess);
    return low;
  };
  I anchor=best(n-1),lo=LLONG_MAX,hi=LLONG_MIN;
  #pragma omp parallel for reduction(min:lo) reduction(max:hi)
  for(int i=st;i<n;i++){
   I fresh=best(i);
   I z=fresh-V[i];lo=min(lo,z);hi=max(hi,z);
   V[i]=fresh-anchor;
   need(-100*S<=V[i]&&V[i]<=100*S);
  }
  cout<<it<<" "<<guess<<" "<<anchor<<" "<<lo<<" "<<hi<<endl;
  guess+=anchor/7;need(guess>=0&&guess<=S);
 }
 fill();
 for(int i=0;i<st;++i){
  auto [a,d]=tree[i];I total=0;
  for(int j=0;j<q;j++)total+=V[a+min(d,j)];
  need(total<=q*V[i]);
 }
 vector<uint8_t> take(n-st);vector<bool> used(price.size());
 for(int i=st;i<n;i++){
  auto& a=op[i-st];I best=LLONG_MAX;int which=-1;
  for(int j=0;j<8;j++)if(price[a.p[j]]!=20*S){
   I r=ceildiv(price[a.p[j]]+V[a.s[j]]-V[i],j+1);
   if(r<best)best=r,which=j;
  }
  need(which>=0);rate=max(rate,best);take[i-st]=which+1;used[a.p[which]]=true;
 }
 for(int i=st;i<n;i++){
  auto& a=op[i-st];int j=take[i-st]-1;
  need(price[a.p[j]]+V[a.s[j]]<=V[i]+(j+1)*rate);
 }
 cout<<q<<" shorter "<<st<<" full "<<n-st<<" used "<<count(used.begin(),used.end(),true)<<" rate "<<rate<<endl;
 if(out!="-"){
  ofstream g(out,ios::binary);
  for(int i=st;i<n;i++){
   uint64_t z=uint64_t(V[i]);
   for(int j=0;j<8;j++)g.put(char((z>>(8*j))&255));
   g.put(char(take[i-st]));
  }
  g.close();need(bool(g));
 }
}
int main(int argc,char**argv){
 try{
  need(argc==4);q=stoi(argv[1]);need(q>=28&&q<=44);
  ifstream f(argv[2]);need(bool(f));run(f,argv[3]);
 }catch(exception&e){cerr<<e.what()<<endl;return 1;}
}
