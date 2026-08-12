// Topic: Heap Sort Algorithm
// Description: Sorts an array in-place in O(n log n) time using Max-Heap construction and extraction.

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Restores max-heap property for subtree rooted at idx within active size heapSize
void heapifyDown(vector<int>& arr, int heapSize, int idx, long long& comparisons) {
    while (true) {
        int largest = idx;
        int left = 2 * idx + 1;
        int right = 2 * idx + 2;

        if (left < heapSize) {
            ++comparisons;
            if (arr[left] > arr[largest]) {
                largest = left;
            }
        }
        if (right < heapSize) {
            ++comparisons;
            if (arr[right] > arr[largest]) {
                largest = right;
            }
        }
        if (largest == idx) {
            break;
        }
        swap(arr[idx], arr[largest]);
        idx = largest;
    }
}

// In-place Heap Sort: Time O(n log n), Auxiliary Space O(1)
long long heapSort(vector<int>& arr) {
    int n = static_cast<int>(arr.size());
    long long comparisons = 0;

    // Phase 1: Build Max-Heap in O(n)
    for (int i = n / 2 - 1; i >= 0; --i) {
        heapifyDown(arr, n, i, comparisons);
    }

    // Phase 2: Repeatedly move max element arr[0] to end and shrink heap
    for (int end = n - 1; end > 0; --end) {
        swap(arr[0], arr[end]);
        heapifyDown(arr, end, 0, comparisons);
    }
    return comparisons;
}

void printVector(const string& label, const vector<int>& arr) {
    cout << label << ": ";
    for (size_t i = 0; i < arr.size(); ++i) {
        cout << arr[i] << (i + 1 < arr.size() ? " " : "");
    }
    cout << '\n';
}

int main() {
    vector<int> data = {41, 19, 73, 8, 52, 34, 91, 27, 65, 12};
    printVector("Before Heap Sort", data);

    long long comparisons = heapSort(data);
    printVector("After Heap Sort ", data);

    cout << "Is sorted? " << (is_sorted(data.begin(), data.end()) ? "YES" : "NO")
         << " | Comparisons: " << comparisons << '\n';

    return 0;
}
