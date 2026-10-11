// Topic: Hamiltonian Cycle using Backtracking
// Description: Finds all Hamiltonian cycles in an undirected graph starting from vertex 0.

#include <iostream>
#include <vector>

using namespace std;

bool isValidNextVertex(int pos, int candidate, const vector<vector<int>>& adj,
                       const vector<int>& path, const vector<bool>& visited) {
    int prev = path[pos - 1];
    // Candidate must be adjacent to previous vertex and not yet visited
    if (adj[prev][candidate] == 0 || visited[candidate]) {
        return false;
    }
    return true;
}

void findHamiltonianCycles(int pos, int n, const vector<vector<int>>& adj,
                           vector<int>& path, vector<bool>& visited, int& cycleCount) {
    if (pos == n) {
        // Check edge back from last vertex to starting vertex 0
        if (adj[path[n - 1]][path[0]] == 1) {
            ++cycleCount;
            cout << "  Cycle " << cycleCount << ": ";
            for (int v : path) {
                cout << v << " -> ";
            }
            cout << path[0] << "\n";
        }
        return;
    }

    for (int v = 1; v < n; ++v) {
        if (isValidNextVertex(pos, v, adj, path, visited)) {
            path[pos] = v;
            visited[v] = true;
            findHamiltonianCycles(pos + 1, n, adj, path, visited, cycleCount);
            visited[v] = false; // Backtrack
            path[pos] = -1;
        }
    }
}

int main() {
    // 5-vertex undirected graph with multiple Hamiltonian cycles
    int n = 5;
    vector<vector<int>> adj = {
        {0, 1, 0, 1, 0},
        {1, 0, 1, 1, 1},
        {0, 1, 0, 0, 1},
        {1, 1, 0, 0, 1},
        {0, 1, 1, 1, 0}
    };

    vector<int> path(n, -1);
    vector<bool> visited(n, false);
    path[0] = 0;
    visited[0] = true;

    int cycleCount = 0;
    cout << "=== Hamiltonian Cycle (Backtracking) ===\n";
    cout << "Finding all Hamiltonian cycles starting at vertex 0:\n\n";
    findHamiltonianCycles(1, n, adj, path, visited, cycleCount);

    if (cycleCount == 0) {
        cout << "No Hamiltonian cycle exists in the graph.\n";
    } else {
        cout << "\nTotal Hamiltonian cycles (directed orientations from 0): " << cycleCount << "\n";
    }

    return 0;
}
