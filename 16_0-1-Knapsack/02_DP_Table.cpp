// Topic: 0/1 Knapsack DP Table & Item Reconstruction
// Description: Reconstructs the exact items chosen from the 0/1 Knapsack DP table.
#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> wt = {2, 3, 4, 5}, val = {3, 4, 5, 6};
    int W = 5, n = static_cast<int>(wt.size());
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));
    for (int i = 1; i <= n; ++i)
        for (int w = 0; w <= W; ++w) {
            dp[i][w] = dp[i - 1][w];
            if (wt[i - 1] <= w) dp[i][w] = max(dp[i][w], val[i - 1] + dp[i - 1][w - wt[i - 1]]);
        }

    cout << "Optimal Value: " << dp[n][W] << " | Selected items (0-indexed): ";
    int w = W;
    for (int i = n; i >= 1; --i) {
        if (dp[i][w] != dp[i - 1][w]) {
            cout << (i - 1) << " ";
            w -= wt[i - 1];
        }
    }
    cout << endl;
    return 0;
}
