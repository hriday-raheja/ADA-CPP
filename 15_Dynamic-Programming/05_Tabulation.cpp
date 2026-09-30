// Topic: DP Bottom-Up Tabulation
// Description: Computes Fibonacci numbers iteratively using a bottom-up DP table.
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 40;
    vector<long long> dp(n + 1, 0);
    dp[1] = 1;
    for (int i = 2; i <= n; ++i) dp[i] = dp[i - 1] + dp[i - 2];
    cout << "Fib(" << n << ") via Tabulation = " << dp[n] << endl;
    return 0;
}
