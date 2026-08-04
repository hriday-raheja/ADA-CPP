// Topic: Big-O Notation Demonstration
// Description: Verifies f(n) <= c * g(n) for n >= n0 across polynomial and quadratic bounds.

#include <iostream>
#include <iomanip>
#include <vector>

using namespace std;

// Example function: f(n) = 3n^2 + 5n + 10
long long f(long long n) {
    return 3 * n * n + 5 * n + 10;
}

// Reference growth function: g(n) = n^2
long long g(long long n) {
    return n * n;
}

// Counts operations of bubble sort in worst case: n*(n-1)/2 <= n^2
long long worstCaseBubbleComparisons(int n) {
    long long comparisons = 0;
    vector<int> arr(n);
    for (int i = 0; i < n; ++i) {
        arr[i] = n - i; // reverse sorted triggers worst-case O(n^2)
    }

    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < n - 1 - i; ++j) {
            ++comparisons;
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
    return comparisons;
}

int main() {
    // Prove 3n^2 + 5n + 10 = O(n^2) using c = 4, n0 = 7
    const long long c = 4;
    const long long n0 = 7;

    cout << "=== Big-O Proof Check: f(n) = 3n^2 + 5n + 10 <= " << c << " * n^2 for n >= " << n0 << " ===\n";
    cout << left << setw(8) << "n" << setw(12) << "f(n)" << setw(14) << "c*g(n)" << "Holds?\n";
    cout << string(44, '-') << '\n';

    for (long long n : {1LL, 3LL, 6LL, 7LL, 10LL, 25LL, 100LL}) {
        long long fn = f(n);
        long long bound = c * g(n);
        bool holds = (fn <= bound);
        cout << left << setw(8) << n << setw(12) << fn << setw(14) << bound
             << (holds ? "YES" : "NO (n < n0)") << '\n';
    }

    cout << "\n=== Bubble Sort Worst-Case Upper Bound O(n^2) ===\n";
    for (int n : {10, 20, 40}) {
        long long cmp = worstCaseBubbleComparisons(n);
        cout << "n = " << setw(3) << n << " | comparisons = " << setw(5) << cmp
             << " <= 0.5 * n^2 (" << (n * n) / 2 << ")\n";
    }

    return 0;
}
