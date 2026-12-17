#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <utility>
using namespace std;

int main() {
    vector<vector<int>> g={{2},{2},{3},{}};
    int n=g.size();
    vector<int> in(n,0), order;
    queue<int> q;
    for (auto& row:g)
        for (int v:row) ++in[v];
    for (int u=0; u<n; u++) if (!in[u]) q.push(u);
    while (!q.empty()) {
        int u=q.front(); q.pop();
        order.push_back(u);
        for (int v:g[u])
            if (--in[v]==0) q.push(v);
    }
    if ((int)order.size()!=n) cout << "Cycle";
    else for (int u:order) cout << u << " ";
}
