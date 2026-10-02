// Topic: Multistage Graph Shortest Path
// Description: Computes minimum cost path from source to sink in a multistage DAG via DP.
#include <iostream>
#include <vector>
#include <limits>
using namespace std;

int main() {
    const int INF = 1e9;
    int N = 8; // vertices 0..7
    vector<vector<int>> cost(N, vector<int>(N, INF));
    cost[0][1] = 1; cost[0][2] = 2; cost[0][3] = 5;
    cost[1][4] = 4; cost[1][5] = 11;
    cost[2][4] = 9; cost[2][5] = 5; cost[2][6] = 16;
    cost[3][6] = 2;
    cost[4][7] = 18; cost[5][7] = 13; cost[6][7] = 2;

    vector<int> dist(N, INF);
    dist[N - 1] = 0;
    for (int i = N - 2; i >= 0; --i) {
        for (int j = i + 1; j < N; ++j) {
            if (cost[i][j] < INF) dist[i] = min(dist[i], cost[i][j] + dist[j]);
        }
    }
    cout << "Minimum cost from 0 to " << N - 1 << ": " << dist[0] << endl;
    return 0;
}
