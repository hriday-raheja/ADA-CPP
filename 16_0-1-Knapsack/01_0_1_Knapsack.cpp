// Topic: 0/1 Knapsack (Dynamic Programming)
// Description: Solves the 0/1 Knapsack optimization problem using a 2D DP table.
#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> wt = {10, 20, 30};
    vector<int> val = {60, 100, 120};
    int W = 50, n = static_cast<int>(wt.size());

    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));
    for (int i = 1; i <= n; ++i) {
        for (int w = 1; w <= W; ++w) {
            dp[i][w] = dp[i - 1][w];
            if (wt[i - 1] <= w) {
                dp[i][w] = max(dp[i][w], val[i - 1] + dp[i - 1][w - wt[i - 1]]);
            }
        }
    }
    cout << "Maximum 0/1 Knapsack Value: " << dp[n][W] << endl;
    return 0;
}
