#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <utility>
using namespace std;

const int N=5;
int adj[N][N]={};
bool seen[N]={};
void edge(int u,int v) { adj[u][v]=adj[v][u]=1; }
void dfs(int u) {
    seen[u]=true;
    cout << u << " ";
    for (int v=0; v<N; v++)
        if (adj[u][v] && !seen[v]) dfs(v);
}
void bfs(int start) {
    queue<int> q;
    q.push(start);
    seen[start]=true;
    while (!q.empty()) {
        int u=q.front(); q.pop();
        cout << u << " ";
        for (int v=0; v<N; v++)
            if (adj[u][v] && !seen[v]) {
                seen[v]=true;
                q.push(v);
            }
    }
}
int main() {
    edge(0,1); edge(0,2); edge(1,3); edge(2,4);
    dfs(0);
    cout << endl;
    fill(seen,seen+N,false);
    bfs(0);
}
