// Topic: Iterative Binary Search
// Description: Finds a target element in a sorted vector in O(log n) time and O(1) space.
#include <iostream>
#include <vector>
using namespace std;

int binarySearchIter(const vector<int>& arr, int target) {
    int low = 0, high = static_cast<int>(arr.size()) - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == target) return mid;
        if (arr[mid] < target) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

int main() {
    vector<int> arr = {5, 12, 19, 24, 38, 45, 70};
    cout << "Found 38 at index: " << binarySearchIter(arr, 38) << endl;
    cout << "Found 10 at index: " << binarySearchIter(arr, 10) << endl;
    return 0;
}
