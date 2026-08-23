// Topic: Optimal Merge Pattern
// Description: Computes minimum total cost to merge sorted files using a min-heap.
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int main() {
    vector<int> fileSizes = {20, 30, 10, 5, 30};
    priority_queue<int, vector<int>, greater<>> minHeap(fileSizes.begin(), fileSizes.end());
    int totalCost = 0;
    while (minHeap.size() > 1) {
        int a = minHeap.top(); minHeap.pop();
        int b = minHeap.top(); minHeap.pop();
        int merged = a + b;
        totalCost += merged;
        minHeap.push(merged);
    }
    cout << "Minimum Merge Cost: " << totalCost << endl;
    return 0;
}
