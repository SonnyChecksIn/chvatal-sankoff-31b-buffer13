// Second, independent proof pass. Reads 9 bytes per length-13 state.
// Suffix indices obtained by recursive lexicographic enumeration, not the search tree.
#include <bits/stdc++.h>
using namespace std;
using I=int64_t;
using Z=__int128_t;
const I C=100000000000000LL;
void demand(bool p){if(!p)throw runtime_error("certificate failure");}
struct Cost{I sum,mass;};
int q;I rate;
map<string,Cost> law;
uint64_t tests=0,seen=0;
vector<I> values[14];
vector<uint8_t> action;
int count1(int x){return __builtin_popcount(unsigned(x));}
void check_law(string w,istream& f){
 int l=w.size(),n=1<<l;
 int a[256][9]={},score[256]={};
 I x[256],N=0,M=0;
 for(int i=0;i<n;i++){
  demand(bool(f>>x[i])&&x[i]>=0&&x[i]<(1LL<<48));
  for(int t=1;t<=l;t++)a[i][t]=a[i][t-1]+((i>>(t-1))&1);
  M+=x[i];N+=a[i][l]*x[i];demand(M<(1LL<<48));
  int set=0;for(int j=0;j<l;j++)if(i>>j&1)set|=1<<(w[j]-48);
  score[i]=count1(set);
 }
 demand(M>0&&law.emplace(w,Cost{N,M}).second);
 for(int c=0;c<n;c++){
  I lhs[9]={};
  for(int b=0;b<n;b++){
   int h=0;for(int j=1;j<=l;j++)h=max(h,a[b][j]-a[c][j]);
   int g=h+a[c][l]-a[b][l],mask=0;
   for(int j=0;j<l;j++)if(a[b][j]-a[c][j+1]==h)mask|=1<<j;
   for(int e=0;e<=g;e++)lhs[e]+=x[b]*(score[mask]*32-(h?((q>36?174:min(153,147+3*(q-31)))):0));
  }
  for(int e=0;e<=a[c][l];e++){demand(lhs[e]<=0);tests++;}
 }
}
int ways(int length,int types){
 static int cache[14][15]={};
 if(!length)return 1;
 int& t=cache[length][types];
 if(!t)t=types*ways(length-1,types)+ways(length-1,types+1);
 return t;
}
int rankof(const string& w){
 int d=0,rank=0;int perm[16];fill_n(perm,16,-1);
 for(size_t j=0;j<w.size();j++){
  int& c=perm[w[j]-48];
  if(c<0)c=d;
  rank+=c*ways(w.size()-j-1,d);
  d=max(d,c+1);
 }
 return rank;
}
void walk(string &w,int d,int goal){
 if(int(w.size())<goal){
  for(int j=0;j<=d;j++){w.push_back('0'+j);walk(w,max(d,j+1),goal);w.pop_back();}
  return;
 }
 int id=rankof(w);
 if(goal==13){
  demand(id==int(seen++));
  int l=action[id];
  Cost p=law.at(w.substr(0,l));
  I delta=values[13][id]+l*rate-values[13-l][rankof(w.substr(l))];
  demand(Z(C)*p.sum<=Z(delta)*p.mass);
 }else{
  demand(id==int(values[goal].size()));
  I u=0;
  for(int j=0;j<=d;j++)u+=values[goal+1][rankof(w+char(48+j))]*(j==d?q-d:1);
  I v=u/q+(u%q>0);
  demand(q*v>=u);values[goal].push_back(v);
 }
}
int main(int argc,char**argv){
 try{
  demand(argc==5);q=stoi(argv[1]);rate=stoll(argv[2]);
  demand(28<=q&&q<=44&&0<rate&&rate<C);
  ifstream f(argv[3]);string w;
  while(f>>w){
   demand(w.size()>=1&&w.size()<=8);char end='0';
   for(char c:w){demand('0'<=c&&c<=end);if(c==end)++end;}
   check_law(w,f);
  }
  demand(f.eof()&&law.size()>0);
  ifstream g(argv[4],ios::binary);
  int n=ways(13,0);demand(n==27644437);
  for(int i=0;i<n;i++){
   uint64_t a=0;
   for(int j=0;j<8;j++){int c=g.get();demand(c>=0);a|=uint64_t(c)<<(8*j);}
   I y=a>>63?-1-I(~a):I(a);
   int l=g.get();demand(l>=1&&l<=8&&-100*C<=y&&y<=100*C);
   values[13].push_back(y);action.push_back(l);
  }
  demand(g.get()==EOF);
  string s;for(int l=12;l>=0;l--)walk(s,0,l);
  walk(s,0,13);demand(seen==27644437);
  cout<<q<<" verified "<<tests<<" local inequalities and "<<seen<<" buffer actions"<<endl;
 }catch(exception&e){cerr<<e.what()<<endl;return 1;}
}
