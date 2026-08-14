// Topic: Merge Sort
// Description: Implements stable O(n log n) Merge Sort using Divide and Conquer.
#include <iostream>
#include <vector>
using namespace std;

void mergeArr(vector<int>& a, int l, int m, int r) {
    vector<int> left(a.begin() + l, a.begin() + m + 1);
    vector<int> right(a.begin() + m + 1, a.begin() + r + 1);
    size_t i = 0, j = 0;
    int k = l;
    while (i < left.size() && j < right.size()) {
        a[k++] = (left[i] <= right[j]) ? left[i++] : right[j++];
    }
    while (i < left.size()) a[k++] = left[i++];
    while (j < right.size()) a[k++] = right[j++];
}

void mergeSort(vector<int>& a, int l, int r) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    mergeSort(a, l, m);
    mergeSort(a, m + 1, r);
    mergeArr(a, l, m, r);
}

int main() {
    vector<int> a = {45, 12, 88, 3, 27, 19};
    mergeSort(a, 0, static_cast<int>(a.size()) - 1);
    for (int x : a) cout << x << " ";
    cout << endl;
    return 0;
}
