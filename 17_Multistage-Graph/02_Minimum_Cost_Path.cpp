// Topic: Multistage Graph Path Reconstruction
// Description: Tracks next-hop vertex decisions to print the minimum cost path across stages.
#include <iostream>
#include <vector>
using namespace std;

int main() {
    const int INF = 1e9;
    int N = 6;
    vector<vector<int>> cost(N, vector<int>(N, INF));
    cost[0][1] = 2; cost[0][2] = 4;
    cost[1][3] = 3; cost[1][4] = 7;
    cost[2][3] = 1; cost[2][4] = 2;
    cost[3][5] = 5; cost[4][5] = 2;

    vector<int> dist(N, INF), nextNode(N, -1);
    dist[N - 1] = 0;
    for (int i = N - 2; i >= 0; --i) {
        for (int j = i + 1; j < N; ++j) {
            if (cost[i][j] + dist[j] < dist[i]) {
                dist[i] = cost[i][j] + dist[j];
                nextNode[i] = j;
            }
        }
    }
    cout << "Path (cost=" << dist[0] << "): ";
    for (int cur = 0; cur != -1; cur = nextNode[cur]) cout << cur << " ";
    cout << endl;
    return 0;
}
