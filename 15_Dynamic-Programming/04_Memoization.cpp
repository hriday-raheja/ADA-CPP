// Topic: DP Top-Down Memoization
// Description: Computes Fibonacci numbers in O(n) using memoized recursion.
#include <iostream>
#include <vector>
using namespace std;

long long fibMemo(int n, vector<long long>& memo) {
    if (n <= 1) return n;
    if (memo[n] != -1) return memo[n];
    return memo[n] = fibMemo(n - 1, memo) + fibMemo(n - 2, memo);
}

int main() {
    int n = 40;
    vector<long long> memo(n + 1, -1);
    cout << "Fib(" << n << ") via Memoization = " << fibMemo(n, memo) << endl;
    return 0;
}
