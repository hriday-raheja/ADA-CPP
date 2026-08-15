// Topic: Hoare vs Lomuto Partitioning
// Description: Demonstrates Hoare two-pointer partitioning scheme for Quick Sort.
#include <iostream>
#include <vector>
using namespace std;

int hoarePartition(vector<int>& a, int low, int high) {
    int pivot = a[low], i = low - 1, j = high + 1;
    while (true) {
        do { ++i; } while (a[i] < pivot);
        do { --j; } while (a[j] > pivot);
        if (i >= j) return j;
        swap(a[i], a[j]);
    }
}

int main() {
    vector<int> a = {8, 4, 7, 3, 10, 2};
    int split = hoarePartition(a, 0, static_cast<int>(a.size()) - 1);
    cout << "Split index: " << split << " -> Array: ";
    for (int x : a) cout << x << " ";
    cout << endl;
    return 0;
}
