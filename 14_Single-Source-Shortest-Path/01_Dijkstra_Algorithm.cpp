// Topic: Dijkstra's Single-Source Shortest Path
// Description: Finds shortest paths from a source vertex in a non-negative weighted graph.
#include <iostream>
#include <queue>
#include <vector>
#include <limits>
using namespace std;

int main() {
    int V = 4;
    vector<vector<pair<int, int>>> adj(V);
    adj[0] = {{1, 5}, {2, 2}};
    adj[2] = {{1, 1}, {3, 6}};
    adj[1] = {{3, 2}};

    vector<int> dist(V, numeric_limits<int>::max());
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    dist[0] = 0;
    pq.push({0, 0});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;
        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
    for (int i = 0; i < V; ++i) cout << "0 -> " << i << ": " << dist[i] << endl;
    return 0;
}
