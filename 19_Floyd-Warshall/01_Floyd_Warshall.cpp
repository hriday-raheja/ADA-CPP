// Topic: Floyd-Warshall All-Pairs Shortest Path Algorithm
// Description: Computes shortest path distances and reconstructs paths between all pairs of vertices using DP.

#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

const int INF = 1e9;

void printPath(int u, int v, const vector<vector<int>>& nextNode) {
    if (nextNode[u][v] == -1) {
        cout << "No path";
        return;
    }
    cout << u;
    while (u != v) {
        u = nextNode[u][v];
        cout << " -> " << u;
    }
}

int main() {
    int n = 4;
    // Directed weighted graph adjacency matrix (INF = no direct edge)
    vector<vector<int>> dist = {
        {0,   3,   INF, 7},
        {8,   0,   2,   INF},
        {5,   INF, 0,   1},
        {2,   INF, INF, 0}
    };

    vector<vector<int>> nextNode(n, vector<int>(n, -1));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (i != j && dist[i][j] < INF) {
                nextNode[i][j] = j;
            } else if (i == j) {
                nextNode[i][j] = i;
            }
        }
    }

    // Core Floyd-Warshall triple loop: k is the intermediate vertex allowed
    for (int k = 0; k < n; ++k) {
        for (int i = 0; i < n; ++i) {
            if (dist[i][k] == INF) continue;
            for (int j = 0; j < n; ++j) {
                if (dist[k][j] == INF) continue;
                if (dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    nextNode[i][j] = nextNode[i][k];
                }
            }
        }
    }

    // Negative cycle detection
    bool hasNegCycle = false;
    for (int i = 0; i < n; ++i) {
        if (dist[i][i] < 0) {
            hasNegCycle = true;
            break;
        }
    }

    cout << "=== Floyd-Warshall All-Pairs Shortest Paths ===\n";
    if (hasNegCycle) {
        cout << "Graph contains a negative-weight cycle.\n";
        return 0;
    }

    cout << "\nShortest Distance Matrix:\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (dist[i][j] == INF) {
                cout << setw(5) << "INF";
            } else {
                cout << setw(5) << dist[i][j];
            }
        }
        cout << "\n";
    }

    cout << "\nSample Reconstructed Paths:\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (i != j) {
                cout << "  " << i << " to " << j << " (cost " << dist[i][j] << "): ";
                printPath(i, j, nextNode);
                cout << "\n";
            }
        }
    }

    return 0;
}
