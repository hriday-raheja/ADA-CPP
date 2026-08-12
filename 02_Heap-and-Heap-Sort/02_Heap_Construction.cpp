// Topic: Heap Construction (Bottom-Up Build-Max-Heap vs Top-Down Insert)
// Description: Implements O(n) Floyd's buildMaxHeap and compares its swap count with repeated insertion.

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Sift-down procedure to maintain max-heap property at index i
void maxHeapify(vector<int>& heap, int n, int i, long long& swaps) {
    while (true) {
        int largest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < n && heap[left] > heap[largest]) {
            largest = left;
        }
        if (right < n && heap[right] > heap[largest]) {
            largest = right;
        }
        if (largest == i) {
            break;
        }
        swap(heap[i], heap[largest]);
        ++swaps;
        i = largest;
    }
}

// Bottom-up Floyd's heap construction: O(n)
long long buildMaxHeapBottomUp(vector<int>& heap) {
    long long swaps = 0;
    int n = static_cast<int>(heap.size());
    for (int i = n / 2 - 1; i >= 0; --i) {
        maxHeapify(heap, n, i, swaps);
    }
    return swaps;
}

// Top-down repeated insertion: O(n log n) worst case
long long buildMaxHeapTopDown(const vector<int>& input, vector<int>& outHeap) {
    outHeap.clear();
    long long swaps = 0;
    for (int val : input) {
        outHeap.push_back(val);
        int idx = static_cast<int>(outHeap.size()) - 1;
        while (idx > 0) {
            int parent = (idx - 1) / 2;
            if (outHeap[parent] < outHeap[idx]) {
                swap(outHeap[parent], outHeap[idx]);
                ++swaps;
                idx = parent;
            } else {
                break;
            }
        }
    }
    return swaps;
}

bool isValidMaxHeap(const vector<int>& heap) {
    int n = static_cast<int>(heap.size());
    for (int i = 0; i < n / 2; ++i) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        if (left < n && heap[i] < heap[left]) return false;
        if (right < n && heap[i] < heap[right]) return false;
    }
    return true;
}

void printArray(const string& label, const vector<int>& arr) {
    cout << label << ": [";
    for (size_t i = 0; i < arr.size(); ++i) {
        cout << arr[i] << (i + 1 < arr.size() ? ", " : "");
    }
    cout << "]\n";
}

int main() {
    // Ascending input triggers worst-case sift-up behavior for top-down insertion
    vector<int> input = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
    vector<int> bottomUp = input;
    vector<int> topDown;

    long long swapsBottom = buildMaxHeapBottomUp(bottomUp);
    long long swapsTop = buildMaxHeapTopDown(input, topDown);

    printArray("Input array       ", input);
    printArray("Bottom-Up Max-Heap", bottomUp);
    printArray("Top-Down Max-Heap ", topDown);

    cout << "\nBottom-Up valid max-heap? " << (isValidMaxHeap(bottomUp) ? "YES" : "NO")
         << " | Swaps: " << swapsBottom << '\n';
    cout << "Top-Down valid max-heap?  " << (isValidMaxHeap(topDown) ? "YES" : "NO")
         << " | Swaps: " << swapsTop << '\n';

    return 0;
}
