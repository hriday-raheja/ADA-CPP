// Topic: Median-of-Three Pivot Selection
// Description: Improves Quick Sort partition balance on sorted/nearly-sorted inputs.
#include <iostream>
#include <vector>
using namespace std;

int medianOfThreeIndex(vector<int>& a, int low, int high) {
    int mid = low + (high - low) / 2;
    if (a[mid] < a[low]) swap(a[mid], a[low]);
    if (a[high] < a[low]) swap(a[high], a[low]);
    if (a[mid] < a[high]) swap(a[mid], a[high]);
    return high; // median placed at high
}

int main() {
    vector<int> arr = {1, 2, 3, 4, 5, 6, 7};
    int pivotIdx = medianOfThreeIndex(arr, 0, static_cast<int>(arr.size()) - 1);
    cout << "Selected median pivot value: " << arr[pivotIdx] << endl;
    return 0;
}
