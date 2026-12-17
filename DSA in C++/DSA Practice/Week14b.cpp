#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <utility>
using namespace std;

int main() {
    vector<vector<pair<int,int>>> g(4);
    g[0]={{1,8},{2,2}};
    g[2]={{1,3},{3,9}};
    g[1]={{3,1}};
    const int INF=1000000000;
    vector<int> dist(4,INF);
    vector<bool> done(4,false);
    dist[0]=0;
    for (int step=0; step<4; step++) {
        int u=-1;
        for (int i=0; i<4; i++)
            if (!done[i] && (u==-1 || dist[i]<dist[u])) u=i;
        if (u==-1 || dist[u]==INF) break;
        done[u]=true;
        for (auto edge:g[u]) {
            int v=edge.first, cost=edge.second;
            dist[v]=min(dist[v],dist[u]+cost);
        }
    }
    for (int d:dist) cout << d << " ";
}
