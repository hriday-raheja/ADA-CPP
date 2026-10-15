// Topic: Travelling Salesman Problem (Dynamic Programming - Held-Karp)
// Description: Computes the exact minimum-cost Hamiltonian tour using bitmask DP and reconstructs the route.

#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

const int INF = 1e9;

int main() {
    int n = 4;
    // Asymmetric / general cost matrix for 4 cities
    vector<vector<int>> cost = {
        {0,  10, 15, 20},
        {5,  0,  9,  10},
        {6,  13, 0,  12},
        {8,  8,  9,  0}
    };

    int totalMasks = 1 << n;
    // dp[mask][u] = minimum cost to visit cities in 'mask', starting at 0 and ending at u
    vector<vector<int>> dp(totalMasks, vector<int>(n, INF));
    vector<vector<int>> parent(totalMasks, vector<int>(n, -1));

    dp[1][0] = 0; // Only city 0 visited, currently at city 0

    for (int mask = 1; mask < totalMasks; ++mask) {
        if ((mask & 1) == 0) continue; // Tour always starts at city 0
        for (int u = 0; u < n; ++u) {
            if (!(mask & (1 << u)) || dp[mask][u] == INF) continue;

            for (int v = 0; v < n; ++v) {
                if (mask & (1 << v)) continue; // Already visited
                int nextMask = mask | (1 << v);
                int newCost = dp[mask][u] + cost[u][v];
                if (newCost < dp[nextMask][v]) {
                    dp[nextMask][v] = newCost;
                    parent[nextMask][v] = u;
                }
            }
        }
    }

    int fullMask = totalMasks - 1;
    int bestCost = INF;
    int lastCity = -1;

    for (int u = 1; u < n; ++u) {
        if (dp[fullMask][u] != INF && dp[fullMask][u] + cost[u][0] < bestCost) {
            bestCost = dp[fullMask][u] + cost[u][0];
            lastCity = u;
        }
    }

    // Reconstruct optimal tour
    vector<int> tour;
    int mask = fullMask;
    int cur = lastCity;
    while (cur != -1) {
        tour.push_back(cur);
        int prev = parent[mask][cur];
        mask ^= (1 << cur);
        cur = prev;
    }
    reverse(tour.begin(), tour.end());
    tour.push_back(0); // Return to start

    cout << "=== Travelling Salesman Problem (Held-Karp Bitmask DP) ===\n";
    cout << "Minimum Tour Cost: " << bestCost << "\n";
    cout << "Optimal Tour: ";
    for (size_t i = 0; i < tour.size(); ++i) {
        cout << tour[i] << (i + 1 < tour.size() ? " -> " : "");
    }
    cout << "\n";

    return 0;
}
