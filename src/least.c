/* Counts saturated planar subgraphs with at least 4 vertices (subgraphs, not only induced ones) and looks for the least
 * number.  TRI is the file written by triangulations.py; if it stops before n vertices, the counts are lower bounds
 * and the output says so.
 *   least TRI all N E           every labelled graph with N <= 8 vertices and E edges
 *   least TRI g6                graphs in graph6 format on standard input
 *   least TRI join A B E        K_{A,B} plus E further edges, every choice of these edges
 *   least TRI ex N              the graph of Section 2 of PROOF.md with N vertices
 *   least TRI forest N S C      C random graphs (seed S) as in the forest lemma; checks 4*count >= (a-mu)(b-mu)
 *   least TRI star N S C [m]    C random graphs as in Case III of the proof of Theorem 1 with no missing pair: K_{a,b} plus
 *                               forests plus one vertex w joined to P and Q, with exactly T(N) edges; checks (15), and the
 *                               count of Step 4: 2*count >= b(b-1-j_B) if x_A >= j_B+1, and the mirror image.
 *                               m = 1: one edge less; then (15) must fail
 *   least TRI free N S C [m]    the same count for forests and sets P, Q of any size (the number of edges is not used).
 *                               m = 1: the count is claimed already for x_A >= 1, which is false
 * all, join, g6: optional last argument, a number B; the exit code is 3 if the least number is smaller than B.
 * Exit codes: 0 fine, 2 bad call or bad data, 3 a claimed bound is violated.                                          */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef struct{int k,aut,b[16];}Tr;
static Tr T[400]; static int nt,n,maxk; static unsigned adj[32]; static long lim,cnt; static int im[16];
static void rec(const Tr*t,int i,unsigned used){
  if(cnt>lim)return; if(i==t->k){cnt++;return;}
  unsigned c=((1u<<n)-1)&~used; for(unsigned x=t->b[i];x;x&=x-1)c&=adj[im[__builtin_ctz(x)]];
  for(;c;c&=c-1){im[i]=__builtin_ctz(c);rec(t,i+1,used|(c&-c));if(cnt>lim)return;} }
/* number of copies, exact if it is at most cap, otherwise some number > cap */
static long count(long cap){long tot=0;for(int t=0;t<nt&&tot<=cap;t++){if(T[t].k>n)break;lim=(cap-tot+1)*T[t].aut;cnt=0;rec(&T[t],0,0);
    if(cnt<=lim&&cnt%T[t].aut){puts("bad automorphism number");exit(2);} tot+=cnt/T[t].aut;} return tot;}
static int edges(void){int e=0;for(int i=0;i<n;i++)e+=__builtin_popcount(adj[i]);return e/2;}
static void put(int i,int j){adj[i]|=1u<<j;adj[j]|=1u<<i;} static void del(int i,int j){adj[i]&=~(1u<<j);adj[j]&=~(1u<<i);}
static long best,att,num; static unsigned keep[32];
static void see(void){long c=count(best);num++;if(c<best){best=c;att=0;memcpy(keep,adj,sizeof adj);}if(c==best)att++;}
static int pi[500],pj[500],np;
static void choose(int from,int left){ if(!left){see();return;} for(int p=from;p+left<=np;p++){put(pi[p],pj[p]);choose(p+1,left-1);del(pi[p],pj[p]);} }
static uint64_t s; static int R(int k){s^=s<<13;s^=s>>7;s^=s<<17;return (int)((s>>20)%(uint64_t)k);}
static int threshold(int v){return (v+1)*(v+1)/4;}
static int root(int*r,int x){while(r[x]!=x)x=r[x];return x;}
int main(int c,char**a){
  if(c<3)return 2; FILE*f=fopen(a[1],"r"); if(!f)return 2;
  while(fscanf(f,"%d %d",&T[nt].k,&T[nt].aut)==2){if(T[nt].k<4||T[nt].k>12||T[nt].aut<1||nt>=399)return 2;int e=0;
    for(int i=0;i<T[nt].k;i++){if(fscanf(f,"%d",&T[nt].b[i])!=1)return 2;e+=__builtin_popcount(T[nt].b[i]);}
    if(e!=3*T[nt].k-6||(nt&&T[nt].k<T[nt-1].k))return 2; maxk=T[nt].k;nt++;}
  if(!nt)return 2; best=1000000000L; long want=-1;
  if(!strcmp(a[2],"all")&&(c==5||c==6)){ n=atoi(a[3]);int E=atoi(a[4]);if(n<4||n>8)return 2; if(c==6)want=atol(a[5]);
    for(int i=0;i<n;i++)for(int j=0;j<i;j++){pi[np]=i;pj[np++]=j;} choose(0,E); printf("all graphs, n=%d, %d edges",n,E); }
  else if(!strcmp(a[2],"join")&&(c==6||c==7)){ int A=atoi(a[3]),B=atoi(a[4]),E=atoi(a[5]);n=A+B;if(n>20||A<1||B<1)return 2; if(c==7)want=atol(a[6]);
    for(int i=0;i<n;i++)for(int j=0;j<i;j++){if(i>=A&&j<A)put(i,j);else{pi[np]=i;pj[np++]=j;}} choose(0,E); printf("K_{%d,%d} plus %d edges, n=%d, %d edges",A,B,E,n,A*B+E); }
  else if(!strcmp(a[2],"g6")&&(c==3||c==4)){ if(c==4)want=atol(a[3]); char l[256];int e0=-1; while(fgets(l,256,stdin)){int v=l[0]-63;if(v<4||v>20||(num&&v!=n))return 2;n=v;memset(adj,0,sizeof adj);int k=0;
      if((int)strlen(l)<1+(n*(n-1)/2+5)/6)return 2; for(int j=1;j<n;j++)for(int i=0;i<j;i++,k++)if(((l[1+k/6]-63)>>(5-k%6))&1)put(i,j); int e=edges(); if(e0>=0&&e!=e0)return 2; e0=e; see();} printf("graph6 input, n=%d, %d edges",n,e0); }
  else if(!strcmp(a[2],"ex")&&c==4){ n=atoi(a[3]);if(n<5||n>20)return 2;int A=(n+1)/2;for(int i=0;i<A;i++)for(int j=A;j<n;j++)put(i,j);
    int two=threshold(n)-A*(n-A)-A/2-(n-A)/2; for(int i=0;i+1<A;i+=2)put(i,i+1); for(int i=A;i+1<n;i+=2)put(i,i+1); if(two){if(A%2)put(A-1,A-2);else put(n-1,n-2);}
    if(edges()!=threshold(n))return 2; see(); int q=n/4; long M=n%4==0?q*q:n%4==3?(q+1)*(q+2):q*(q+2); printf("example, n=%d: %ld copies, formula %ld%s\n",n,best,M,maxk<n?" (triangulations with few vertices only)":""); return best==M?0:3; }
  else if(!strcmp(a[2],"forest")&&(c==6||c==7)){ n=atoi(a[3]);s=(uint64_t)atoll(a[4])*0x9E3779B97F4A7C15ULL+1;long C=atol(a[5]),tries=0,tight=0,withmu=0;int low=c==7?atoi(a[6]):0;if(n<6||n>20)return 2;for(int i=0;i<20;i++)R(2);
    while(num<C){ if(++tries>100000*C)return 2; int A=n/2-1+R(3),B=n-A,mu=0; memset(adj,0,sizeof adj);for(int i=0;i<A;i++)for(int j=A;j<n;j++)put(i,j);
      int r[32],ea=0;for(int i=0;i<n;i++)r[i]=i; int lo=threshold(n)-low-A*B,hi=n-2; if(lo>hi)continue; int in=lo+R(hi-lo+1);
      for(int k=0;k<200&&ea<in;k++){int side=R(2),i=side?A+R(B):R(A),j=side?A+R(B):R(A);int x=root(r,i),y=root(r,j);if(x!=y){r[x]=y;put(i,j);ea++;}}
      while(edges()>threshold(n)-low){int i=R(A),j=A+R(B);if(R(3)&&mu){i=0;} if(adj[i]>>j&1){del(i,j);mu++;}}
      if(edges()<threshold(n)-low||mu>=A||mu>=B)continue; num++; if(mu)withmu++; long c4=(long)(A-mu)*(B-mu),v=count(c4); if(4*v<c4){printf("forest lemma violated: n=%d a=%d b=%d mu=%d count %ld\n",n,A,B,mu,v);return 3;} if(4*v==c4)tight++; }
    printf("forest lemma: n=%d, %ld random graphs, %ld with missing pairs, %ld times equality\n",n,num,withmu,tight); return withmu?0:2; }
  else if((!strcmp(a[2],"star")||!strcmp(a[2],"free"))&&(c==6||c==7)){ int fre=a[2][0]=='f',m1=c==7?atoi(a[6]):0;
    n=atoi(a[3]);s=(uint64_t)atoll(a[4])*0x9E3779B97F4A7C15ULL+1;long C=atol(a[5]),tight=0,unhit=0,tries=0;if(n<7||n>maxk)return 2;for(int i=0;i<20;i++)R(2);
    while(num<C){ if(++tries>100000*C)return 2; int m=n-1,A=m/2+(m%2?R(2):R(3)-1),w=n-1; memset(adj,0,sizeof adj);for(int i=0;i<A;i++)for(int j=A;j<m;j++)put(i,j); int B=m-A;
      int r[32],p=A,q=B;for(int i=0;i<n;i++)r[i]=i; int in=R(m-1);for(int k=0;k<in;k++){int side=R(2),i=side?A+R(B):R(A),j=side?A+R(B):R(A);int x=root(r,i),y=root(r,j);if(x!=y){r[x]=y;put(i,j);if(side)q--;else p--;}}
      int need=fre?2+R(m-2):threshold(n)-m1-edges(),dw=0;if(need>m||need<2)continue; while(dw<need){int i=R(m);if(!(adj[w]>>i&1)){put(i,w);dw++;}}
      int hit[32]={0},ja=0,jb=0,P=0,Q=0;for(int i=0;i<m;i++)if(adj[w]>>i&1){hit[root(r,i)]=1;if(i<A)P++;else Q++;}
      for(int i=0;i<m;i++)if(root(r,i)==i&&!hit[i]){if(i<A)ja++;else jb++;}
      if(!P||!Q)continue; int xa=P-(p-ja),xb=Q-(q-jb),low=fre&&m1; long want2=0;
      if(xa>=(low?1:jb+1))want2=(long)B*(B-jb-1); if(xb>=(low?1:ja+1)&&(long)A*(A-ja-1)>want2)want2=(long)A*(A-ja-1);
      if(!fre&&xa+xb<ja+jb+1){printf("inequality (15) violated: n=%d, x_A=%d x_B=%d j_A=%d j_B=%d\n",n,xa,xb,ja,jb);return 3;} if(want2<=0)continue;
      num++; if(ja+jb)unhit++; long v=count(want2); if(2*v<want2){printf("Step 4 count too small, n=%d a=%d b=%d x_A=%d x_B=%d j_A=%d j_B=%d count %ld, claimed %ld/2\n",n,A,B,xa,xb,ja,jb,v,want2);return 3;} if(2*v==want2)tight++; }
    printf("one special vertex%s: n=%d, %ld random graphs, %ld with components not joined to w, %ld times equality\n",fre?", any number of edges":"",n,num,unhit,tight); return unhit?0:2; }
  else return 2;
  if(!num)return 2;
  printf(": %ld graphs, least number %ld%s, attained %ld times\n",num,best,maxk<n?" (lower bound, triangulations with few vertices only)":"",att);
  return best<want?3:0; }
