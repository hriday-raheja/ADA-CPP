// Topic: Quick Sort
// Description: In-place divide-and-conquer Quick Sort implementation.
#include <iostream>
#include <vector>
using namespace std;

int partitionLomuto(vector<int>& a, int low, int high) {
    int pivot = a[high], i = low - 1;
    for (int j = low; j < high; ++j) {
        if (a[j] <= pivot) swap(a[++i], a[j]);
    }
    swap(a[i + 1], a[high]);
    return i + 1;
}

void quickSort(vector<int>& a, int low, int high) {
    if (low < high) {
        int p = partitionLomuto(a, low, high);
        quickSort(a, low, p - 1);
        quickSort(a, p + 1, high);
    }
}

int main() {
    vector<int> a = {33, 10, 55, 71, 29, 4};
    quickSort(a, 0, static_cast<int>(a.size()) - 1);
    for (int x : a) cout << x << " ";
    cout << endl;
    return 0;
}
