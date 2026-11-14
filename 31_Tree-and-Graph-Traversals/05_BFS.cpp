// Topic: Graph Breadth-First Search (BFS)
// Description: Queue-based level-order BFS traversal on a graph.
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int main() {
    vector<vector<int>> g = {{1, 2}, {0, 3}, {0, 3}, {1, 2}};
    vector<bool> vis(4, false);
    queue<int> q;
    vis[0] = true; q.push(0);
    cout << "BFS: ";
    while (!q.empty()) {
        int u = q.front(); q.pop();
        cout << u << " ";
        for (int v : g[u]) if (!vis[v]) { vis[v] = true; q.push(v); }
    }
    cout << endl;
    return 0;
}
