// Topic: Prim's MST Algorithm
// Description: Greedy Minimum Spanning Tree growing from a single source vertex.
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int main() {
    int V = 5;
    vector<vector<pair<int, int>>> adj(V);
    auto add = [&](int u, int v, int w) { adj[u].push_back({v, w}); adj[v].push_back({u, w}); };
    add(0, 1, 2); add(0, 3, 6); add(1, 2, 3); add(1, 3, 8); add(1, 4, 5); add(2, 4, 7); add(3, 4, 9);

    vector<bool> vis(V, false);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    pq.push({0, 0});
    int mstCost = 0;
    while (!pq.empty()) {
        auto [w, u] = pq.top(); pq.pop();
        if (vis[u]) continue;
        vis[u] = true;
        mstCost += w;
        for (auto [v, ew] : adj[u]) if (!vis[v]) pq.push({ew, v});
    }
    cout << "Prim MST Cost: " << mstCost << endl;
    return 0;
}
