// Topic: Time Complexity Demonstration
// Description: Counts primitive operations across O(1), O(log n), O(n), O(n log n), and O(n^2) routines.

#include <iostream>
#include <iomanip>
#include <vector>
#include <string>

using namespace std;

// O(1) - Constant time: single arithmetic formula regardless of n
long long constantSum(long long n, long long& ops) {
    ops = 3; // multiplication, addition, division
    return n * (n + 1) / 2;
}

// O(log n) - Logarithmic time: halving the search space each iteration
long long logarithmicSteps(long long n, long long& ops) {
    ops = 0;
    long long value = n;
    while (value > 1) {
        value /= 2;
        ++ops; // one division step per level
    }
    return value;
}

// O(n) - Linear time: single pass accumulation
long long linearSum(long long n, long long& ops) {
    ops = 0;
    long long sum = 0;
    for (long long i = 1; i <= n; ++i) {
        sum += i;
        ++ops;
    }
    return sum;
}

// O(n log n) - Linearithmic time: outer linear loop with inner logarithmic loop
long long linearithmicWork(long long n, long long& ops) {
    ops = 0;
    long long checksum = 0;
    for (long long i = 1; i <= n; ++i) {
        for (long long j = n; j > 1; j /= 2) {
            checksum += (i + j);
            ++ops;
        }
    }
    return checksum;
}

// O(n^2) - Quadratic time: nested loops over n elements
long long quadraticPairs(long long n, long long& ops) {
    ops = 0;
    long long count = 0;
    for (long long i = 0; i < n; ++i) {
        for (long long j = 0; j < n; ++j) {
            ++count;
            ++ops;
        }
    }
    return count;
}

int main() {
    vector<long long> inputSizes = {8, 32, 128, 512};

    cout << "=== Empirical Operation Count Comparison ===\n";
    cout << left
         << setw(8) << "n"
         << setw(10) << "O(1)"
         << setw(12) << "O(log n)"
         << setw(10) << "O(n)"
         << setw(14) << "O(n log n)"
         << setw(12) << "O(n^2)" << '\n';
    cout << string(66, '-') << '\n';

    for (long long n : inputSizes) {
        long long opsConst = 0, opsLog = 0, opsLin = 0, opsNLogN = 0, opsQuad = 0;
        long long s1 = constantSum(n, opsConst);
        logarithmicSteps(n, opsLog);
        long long s2 = linearSum(n, opsLin);
        linearithmicWork(n, opsNLogN);
        quadraticPairs(n, opsQuad);

        // Verify constant formula matches linear summation
        if (s1 != s2) {
            cerr << "Mismatch detected for n = " << n << '\n';
            return 1;
        }

        cout << left
             << setw(8) << n
             << setw(10) << opsConst
             << setw(12) << opsLog
             << setw(10) << opsLin
             << setw(14) << opsNLogN
             << setw(12) << opsQuad << '\n';
    }

    return 0;
}
