// Topic: Recursive Binary Search
// Description: Divide-and-conquer recursive binary search on a sorted array.
#include <iostream>
#include <vector>
using namespace std;

int binarySearchRec(const vector<int>& arr, int low, int high, int target) {
    if (low > high) return -1;
    int mid = low + (high - low) / 2;
    if (arr[mid] == target) return mid;
    if (arr[mid] > target) return binarySearchRec(arr, low, mid - 1, target);
    return binarySearchRec(arr, mid + 1, high, target);
}

int main() {
    vector<int> arr = {2, 7, 14, 21, 35, 50};
    cout << "Index of 21: " << binarySearchRec(arr, 0, static_cast<int>(arr.size()) - 1, 21) << endl;
    return 0;
}
