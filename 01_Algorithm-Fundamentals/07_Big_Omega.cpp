// Topic: Big-Omega Notation Demonstration
// Description: Verifies lower bound c * g(n) <= f(n) and shows Omega(n) lower bound for array max search.

#include <iostream>
#include <iomanip>
#include <vector>

using namespace std;

// Example function: f(n) = 2n^2 + 4n + 7
long long f(long long n) {
    return 2 * n * n + 4 * n + 7;
}

// Reference growth function: g(n) = n^2
long long g(long long n) {
    return n * n;
}

// Finding maximum in an unsorted array requires inspecting every element: Omega(n)
int findMaxWithCount(const vector<int>& arr, long long& inspections) {
    inspections = 1;
    int maxVal = arr[0];
    for (size_t i = 1; i < arr.size(); ++i) {
        ++inspections;
        if (arr[i] > maxVal) {
            maxVal = arr[i];
        }
    }
    return maxVal;
}

int main() {
    // Prove 2n^2 + 4n + 7 = Omega(n^2) using c = 2, n0 = 1
    const long long c = 2;
    const long long n0 = 1;

    cout << "=== Big-Omega Proof Check: f(n) = 2n^2 + 4n + 7 >= " << c << " * n^2 for n >= " << n0 << " ===\n";
    cout << left << setw(8) << "n" << setw(12) << "c*g(n)" << setw(12) << "f(n)" << "Holds?\n";
    cout << string(42, '-') << '\n';

    for (long long n : {1LL, 2LL, 5LL, 10LL, 50LL}) {
        long long lower = c * g(n);
        long long fn = f(n);
        cout << left << setw(8) << n << setw(12) << lower << setw(12) << fn
             << (lower <= fn ? "YES" : "NO") << '\n';
    }

    cout << "\n=== Unsorted Array Maximum Lower Bound Omega(n) ===\n";
    for (int n : {5, 15, 30}) {
        vector<int> data(n);
        for (int i = 0; i < n; ++i) {
            data[i] = (i * 17 + 3) % 100;
        }
        long long inspections = 0;
        int mx = findMaxWithCount(data, inspections);
        cout << "n = " << setw(3) << n << " | max = " << setw(3) << mx
             << " | elements inspected = " << inspections << " (>= n)\n";
    }

    return 0;
}
