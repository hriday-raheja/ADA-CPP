// Topic: Big-Theta Notation Demonstration
// Description: Verifies tight bound c1 * g(n) <= f(n) <= c2 * g(n) and Theta(n log n) Merge Sort work.

#include <iostream>
#include <iomanip>
#include <vector>

using namespace std;

// Example function: f(n) = 4n^2 + 3n + 5
long long f(long long n) {
    return 4 * n * n + 3 * n + 5;
}

// Tight reference function: g(n) = n^2
long long g(long long n) {
    return n * n;
}

// Merge Sort comparison counter demonstrating Theta(n log n) across all input orders
void mergeAndCount(vector<int>& arr, int left, int mid, int right, long long& steps) {
    vector<int> leftPart(arr.begin() + left, arr.begin() + mid + 1);
    vector<int> rightPart(arr.begin() + mid + 1, arr.begin() + right + 1);

    size_t i = 0, j = 0;
    int k = left;
    while (i < leftPart.size() && j < rightPart.size()) {
        ++steps;
        if (leftPart[i] <= rightPart[j]) {
            arr[k++] = leftPart[i++];
        } else {
            arr[k++] = rightPart[j++];
        }
    }
    while (i < leftPart.size()) {
        arr[k++] = leftPart[i++];
        ++steps;
    }
    while (j < rightPart.size()) {
        arr[k++] = rightPart[j++];
        ++steps;
    }
}

void mergeSortCount(vector<int>& arr, int left, int right, long long& steps) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSortCount(arr, left, mid, steps);
    mergeSortCount(arr, mid + 1, right, steps);
    mergeAndCount(arr, left, mid, right, steps);
}

int main() {
    // Prove 4n^2 + 3n + 5 = Theta(n^2) with c1 = 4, c2 = 5, n0 = 5
    const long long c1 = 4, c2 = 5, n0 = 5;

    cout << "=== Big-Theta Check: " << c1 << "n^2 <= 4n^2 + 3n + 5 <= " << c2 << "n^2 for n >= " << n0 << " ===\n";
    cout << left << setw(8) << "n" << setw(12) << "c1*n^2" << setw(12) << "f(n)" << setw(12) << "c2*n^2" << "Tight?\n";
    cout << string(52, '-') << '\n';

    for (long long n : {2LL, 4LL, 5LL, 10LL, 40LL}) {
        long long low = c1 * g(n);
        long long fn = f(n);
        long long high = c2 * g(n);
        bool holds = (low <= fn && fn <= high);
        cout << left << setw(8) << n << setw(12) << low << setw(12) << fn
             << setw(12) << high << (holds ? "YES" : "NO (n < n0)") << '\n';
    }

    cout << "\n=== Merge Sort Steps Across Input Orders (Theta(n log n)) ===\n";
    for (int n : {16, 64, 256}) {
        vector<int> sortedArr(n), reversedArr(n);
        for (int i = 0; i < n; ++i) {
            sortedArr[i] = i;
            reversedArr[i] = n - i;
        }
        long long stepsSorted = 0, stepsReversed = 0;
        mergeSortCount(sortedArr, 0, n - 1, stepsSorted);
        mergeSortCount(reversedArr, 0, n - 1, stepsReversed);
        cout << "n = " << setw(3) << n
             << " | sorted steps = " << setw(5) << stepsSorted
             << " | reversed steps = " << setw(5) << stepsReversed << '\n';
    }

    return 0;
}
