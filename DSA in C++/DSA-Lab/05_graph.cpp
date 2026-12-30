#include <iostream>
#include <queue>
#include <vector>
using namespace std;
const int N = 5;
vector<int> adj[N];
void edge(int u, int v)
{
    adj[u].push_back(v);
    adj[v].push_back(u); // remove for a directed edge u to v
}
void dfs(int u, bool seen[])
{
    seen[u] = true;
    cout << u << " ";
    for (int v : adj[u])
        if (!seen[v])
            dfs(v, seen);
}
void bfs(int start)
{
    bool seen[N] = {};
    queue<int> q;
    q.push(start);
    seen[start] = true;
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        cout << u << " ";
        for (int v : adj[u])
        {
            if (!seen[v])
            {
                seen[v] = true;
                q.push(v);
            }
        }
    }
}
int main()
{
    edge(0, 1);
    edge(0, 2);
    edge(1, 3);
    edge(1, 4);
    bfs(0); // 0 1 2 3 4
    cout << "\n";
    bool seen[N] = {};
    dfs(0, seen); // 0 1 3 4 2
}
