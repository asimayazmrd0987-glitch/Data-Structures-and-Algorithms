/*Dijkstra's algorithm (say "DIKE-stra") finds the shortest path 
from one starting node to all other nodes in a weighted graph with
no negative weights.*/

#include <iostream>
using namespace std;

const int N = 5;          // number of nodes: A B C D E
const int INF = 1000000;  // means "no route yet"

// prints the path from the start node to 'node'
void printPath(int previous[], int node) {
    if (previous[node] != -1) {
        printPath(previous, previous[node]);
        cout << " -> ";
    }
    cout << char('A' + node);
}

int main() {
    // graph[i][j] = weight of edge i-j, 0 means no edge
    int graph[N][N] = {
    //   A  B  C  D  E
        {0, 4, 1, 0, 0},  // A
        {4, 0, 2, 1, 0},  // B
        {1, 2, 0, 5, 0},  // C
        {0, 1, 5, 0, 3},  // D
        {0, 0, 0, 3, 0}   // E
    };

    int dist[N];
    int previous[N];
    bool visited[N];

    // Step 1: initialise
    for (int i = 0; i < N; i++) {
        dist[i] = INF;
        previous[i] = -1;
        visited[i] = false;
    }
    dist[0] = 0;  // start at A

    for (int count = 0; count < N; count++) {
        // Step 2: pick the unvisited node with the smallest distance
        int u = -1;
        for (int i = 0; i < N; i++) {
            if (!visited[i] && (u == -1 || dist[i] < dist[u]))
                u = i;
        }
        visited[u] = true;

        // Step 3: update its neighbours
        for (int v = 0; v < N; v++) {
            if (graph[u][v] != 0 && !visited[v]
                && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                previous[v] = u;
            }
        }
    }

    // Step 4: print results
    for (int i = 0; i < N; i++) {
        cout << char('A' + i) << ": distance = " << dist[i] << ", path = ";
        printPath(previous, i);
        cout << endl;
    }
    return 0;
}