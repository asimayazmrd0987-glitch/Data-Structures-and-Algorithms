#include <iostream>
#include <queue>
#include <vector>
using namespace std;
using Graph = vector<vector<int>>;

// Mark first so a cycle cannot send us back forever.
void dfs(const Graph& g, int u, vector<bool>& seen) {
    seen[u] = true;
    cout << " " << u;
    for (int v : g[u])
        if (!seen[v]) dfs(g, v, seen);
}

// Distances count edges in an unweighted graph. -1 means unreachable.
vector<int> bfs(const Graph& g, int start) {
    vector<int> distance(g.size(), -1);
    queue<int> pending;
    distance[start] = 0;
    pending.push(start);
    while (!pending.empty()) {
        int u = pending.front();
        pending.pop();
        for (int v : g[u]) {
            if (distance[v] != -1) continue;
            distance[v] = distance[u] + 1;
            pending.push(v);
        }
    }
    return distance;
}

int main() {
    Graph g = {{1,2}, {0,3}, {0,3}, {1,2}, {}};
    vector<bool> seen(g.size(), false);
    cout << "DFS:";
    dfs(g, 0, seen);
    cout << "\nDistance:";
    for (int d : bfs(g, 0)) cout << " " << d;
    cout << '\n';
}
