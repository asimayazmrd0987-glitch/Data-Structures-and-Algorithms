#include <iostream>
#include <string>
#include <vector>
#include <queue>
using namespace std;
const int INF=1000000000;
struct Edge{ int u,v,w; };
using Adj=vector<vector<pair<int,int>>>;
bool edgeLess(const Edge&a,const Edge&b){ if(a.w!=b.w) return a.w<b.w; if(a.u!=b.u) return a.u<b.u; return a.v<b.v; }
Adj makeAdj(int n,const vector<Edge>& E){
    Adj g(n+1); for(const Edge&e:E){ g[e.u].push_back({e.v,e.w}); g[e.v].push_back({e.u,e.w}); }
    for(auto& L:g) for(size_t i=1;i<L.size();i++){ auto x=L[i]; size_t j=i;   // insertion sort neighbours
        while(j&&L[j-1].first>x.first){ L[j]=L[j-1]; --j; } L[j]=x; }
    return g; }
vector<int> bfs(const Adj&g,int s,vector<pair<int,int>>& tree){
    vector<bool> seen(g.size(),false); vector<int> order; queue<int> q; q.push(s); seen[s]=true;
    while(!q.empty()){ int u=q.front(); q.pop(); order.push_back(u);
        for(auto [v,w]:g[u]) if(!seen[v]){ seen[v]=true; tree.push_back({u,v}); q.push(v); } }
    return order; }
void dfsVisit(const Adj&g,int u,vector<bool>&seen,vector<int>&order,vector<pair<int,int>>&tree){
    seen[u]=true; order.push_back(u);
    for(auto [v,w]:g[u]) if(!seen[v]){ tree.push_back({u,v}); dfsVisit(g,v,seen,order,tree); } }
vector<int> dfs(const Adj&g,int s,vector<pair<int,int>>& tree){
    vector<bool> seen(g.size(),false); vector<int> order; dfsVisit(g,s,seen,order,tree); return order; }
string val(int d){ return d==INF?"inf":to_string(d); }
void dijkstra(const Adj&g,int s,vector<int>&dist,vector<int>&pred,bool trace){
    int n=g.size()-1; dist.assign(n+1,INF); pred.assign(n+1,0); vector<bool> done(n+1,false); dist[s]=0;
    for(int it=1;it<=n;it++){
        int u=0; for(int v=1;v<=n;v++) if(!done[v]&&(!u||dist[v]<dist[u])) u=v;   // ties: lowest number
        if(dist[u]==INF) break;
        done[u]=true; string upd;
        for(auto [v,w]:g[u]) if(!done[v]){ int alt=dist[u]+w;
            if(alt<dist[v]||(alt==dist[v]&&u<pred[v])){
                upd+="d[v"+to_string(v)+"]: "+val(dist[v])+" to "+to_string(alt)+", pred=v"+to_string(u)+"; ";
                dist[v]=alt; pred[v]=u; } }
        if(trace){ cout<<"DIJ|"<<it<<"|v"<<u<<" ("<<dist[u]<<")|"<<(upd.empty()?"no change":upd)<<"|";
            for(int v=1;v<=n;v++) cout<<val(dist[v])<<(v<n?",":"|");
            for(int v=1;v<=n;v++) cout<<(pred[v]?"v"+to_string(pred[v]):"-")<<(v<n?",":"\n"); } } }
vector<int> path(const vector<int>&pred,int s,int t){
    vector<int> r; for(int v=t;v;v=pred[v]){ r.insert(r.begin(),v); if(v==s) return r; } return {}; }
struct DSU{ vector<int> p,sz; DSU(int n):p(n+1),sz(n+1,1){ for(int i=0;i<=n;i++) p[i]=i; }
    int find(int x){ return p[x]==x?x:p[x]=find(p[x]); }                 // path compression
    bool unite(int a,int b){ a=find(a); b=find(b); if(a==b) return false;
        if(sz[a]<sz[b]) swap(a,b);
        p[b]=a; sz[a]+=sz[b]; return true; } };  // union by size
void mergeSort(vector<Edge>&a,int l,int r){
    if(r-l<2) return;
    int m=(l+r)/2; mergeSort(a,l,m); mergeSort(a,m,r);
    vector<Edge> t; int i=l,j=m;
    while(i<m&&j<r) t.push_back(edgeLess(a[j],a[i])?a[j++]:a[i++]);
    while(i<m) t.push_back(a[i++]);
    while(j<r) t.push_back(a[j++]);
    for(int k=0;k<(int)t.size();k++) a[l+k]=t[k]; }
int kruskal(int n,vector<Edge> E,int&used,bool trace){
    mergeSort(E,0,E.size()); DSU d(n); int total=0; used=0;
    for(const Edge&e:E){ if(used==n-1) break; bool ok=d.unite(e.u,e.v); if(ok){ used++; total+=e.w; }
        if(trace) cout<<"KRU|"<<e.u<<"|"<<e.v<<"|"<<e.w<<"|"<<(ok?"ACCEPT":"REJECT")<<"|"<<total<<"\n"; }
    return total; }
int prim(const Adj&g,int s,int&used,bool trace){
    int n=g.size()-1,total=0; used=0; vector<bool> in(n+1,false); in[s]=true;
    while(used<n-1){ Edge best{0,0,INF};
        for(int u=1;u<=n;u++) if(in[u]) for(auto [v,w]:g[u]) if(!in[v]){
            Edge c{u,v,w}; if(!best.u||edgeLess(c,best)) best=c; }
        if(!best.u) break;
        in[best.v]=true; used++; total+=best.w;
        if(trace) cout<<"PRIM|"<<used<<"|"<<best.u<<"|"<<best.v<<"|"<<best.w<<"|"<<total<<"\n"; }
    return total; }
int main(int argc,char**argv){
    int K=argc>1?stoi(argv[1]):5804;
    vector<Edge> E={{1,2,2},{1,3,4},{1,4,1},{2,4,3},{2,5,10},{3,4,2},{3,6,5},{4,5,7},{4,6,8},{4,7,4},{5,7,6},{6,7,1}};
    for(Edge&e:E){ int base=e.w, add=(K+2*e.u+3*e.v)%5; e.w=base+add; cout<<"W|"<<e.u<<"|"<<e.v<<"|"<<base<<"|"<<add<<"|"<<e.w<<"\n"; }
    Adj g=makeAdj(7,E);
    for(int mode=0;mode<2;mode++){ vector<pair<int,int>> tree; auto o=mode?dfs(g,1,tree):bfs(g,1,tree);
        cout<<(mode?"DFS|":"BFS|"); for(int v:o) cout<<"v"<<v<<" "; cout<<"|";
        for(auto [a,b]:tree) cout<<"v"<<a<<"-v"<<b<<" ";
        cout<<"\n"; }
    vector<int> dist,pred; dijkstra(g,1,dist,pred,true);
    cout<<"PATH|"; for(int v:path(pred,1,6)) cout<<"v"<<v<<" "; cout<<"|"<<dist[6]<<"\n";
    int u1,u2; int kt=kruskal(7,E,u1,true); int pt=prim(g,1,u2,true); cout<<"MST|"<<kt<<"|"<<pt<<"\n";
    cout<<"--- tests ---\n";
    Adj d=makeAdj(4,{{1,2,5}}); vector<pair<int,int>> t; vector<int> ds,pr;
    cout<<"BFS1 personalized graph visits 7: "<<(bfs(g,1,t).size()==7?"PASS":"FAIL")<<"\n"; t.clear();
    cout<<"BFS2 disconnected graph visits 2: "<<(bfs(d,1,t).size()==2?"PASS":"FAIL")<<"\n"; t.clear();
    cout<<"BFS3 isolated start visits 1: "<<(bfs(d,3,t).size()==1?"PASS":"FAIL")<<"\n"; t.clear();
    cout<<"DFS1 personalized graph has 6 tree edges: "<<(dfs(g,1,t).size()==7&&t.size()==6?"PASS":"FAIL")<<"\n"; t.clear();
    cout<<"DFS2 cycle not revisited: "<<(dfs(makeAdj(3,{{1,2,1},{2,3,1},{1,3,1}}),1,t).size()==3?"PASS":"FAIL")<<"\n"; t.clear();
    cout<<"DFS3 disconnected graph visits 2: "<<(dfs(d,1,t).size()==2?"PASS":"FAIL")<<"\n";
    cout<<"DIJ1 v1 to v6 = 12: "<<(dist[6]==12?"PASS":"FAIL")<<"\n";
    dijkstra(d,1,ds,pr,false); cout<<"DIJ2 unreachable vertex stays inf with empty path: "<<(ds[3]==INF&&path(pr,1,3).empty()?"PASS":"FAIL")<<"\n";
    dijkstra(makeAdj(4,{{1,2,1},{1,3,1},{2,4,1},{3,4,1}}),1,ds,pr,false);
    cout<<"DIJ3 equal paths keep lower predecessor: "<<(ds[4]==2&&pr[4]==2?"PASS":"FAIL")<<"\n";
    int u; cout<<"KRU1 personalized MST has 6 edges: "<<(u1==6?"PASS":"FAIL")<<"\n";
    int x=kruskal(3,{{1,2,1},{2,3,1},{1,3,1}},u,false); cout<<"KRU2 equal-weight cycle: "<<(x==2&&u==2?"PASS":"FAIL")<<"\n";
    kruskal(4,{{1,2,5}},u,false); cout<<"KRU3 disconnected graph reports no spanning tree: "<<(u<3?"PASS":"FAIL")<<"\n";
}
