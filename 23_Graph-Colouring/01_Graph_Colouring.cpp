// Topic: M-Coloring Graph Problem using Backtracking
// Description: Colors an undirected graph with at most M colors so no two adjacent vertices share a color.

#include <iostream>
#include <vector>

using namespace std;

bool isSafeColor(int vertex, int color, const vector<vector<int>>& adj,
                 const vector<int>& colors) {
    for (int neighbor = 0; neighbor < static_cast<int>(adj.size()); ++neighbor) {
        if (adj[vertex][neighbor] == 1 && colors[neighbor] == color) {
            return false;
        }
    }
    return true;
}

bool graphColoringUtil(int vertex, int m, const vector<vector<int>>& adj,
                       vector<int>& colors) {
    int n = static_cast<int>(adj.size());
    if (vertex == n) {
        return true;
    }

    for (int c = 1; c <= m; ++c) {
        if (isSafeColor(vertex, c, adj, colors)) {
            colors[vertex] = c;
            if (graphColoringUtil(vertex + 1, m, adj, colors)) {
                return true;
            }
            colors[vertex] = 0; // Backtrack
        }
    }
    return false;
}

void printAllColorings(int vertex, int m, const vector<vector<int>>& adj,
                       vector<int>& colors, int& totalSolutions) {
    int n = static_cast<int>(adj.size());
    if (vertex == n) {
        ++totalSolutions;
        if (totalSolutions <= 5) {
            cout << "  Coloring #" << totalSolutions << ": [ ";
            for (int c : colors) {
                cout << c << " ";
            }
            cout << "]\n";
        }
        return;
    }

    for (int c = 1; c <= m; ++c) {
        if (isSafeColor(vertex, c, adj, colors)) {
            colors[vertex] = c;
            printAllColorings(vertex + 1, m, adj, colors, totalSolutions);
            colors[vertex] = 0;
        }
    }
}

int main() {
    // 4-vertex graph (diamond: 0-1, 1-2, 2-3, 3-0, 0-2) -> chromatic number = 3
    vector<vector<int>> adj = {
        {0, 1, 1, 1},
        {1, 0, 1, 0},
        {1, 1, 0, 1},
        {1, 0, 1, 0}
    };
    int n = static_cast<int>(adj.size());

    cout << "=== M-Coloring Graph Problem (Backtracking) ===\n";

    for (int m = 2; m <= 3; ++m) {
        vector<int> colors(n, 0);
        cout << "\nTrying M = " << m << " colors:\n";
        if (graphColoringUtil(0, m, adj, colors)) {
            cout << "  Feasible! Sample valid coloring: [ ";
            for (int c : colors) {
                cout << c << " ";
            }
            cout << "]\n";

            vector<int> allColors(n, 0);
            int total = 0;
            printAllColorings(0, m, adj, allColors, total);
            cout << "  Total valid " << m << "-colorings: " << total << "\n";
        } else {
            cout << "  Not feasible with " << m << " colors.\n";
        }
    }

    return 0;
}
