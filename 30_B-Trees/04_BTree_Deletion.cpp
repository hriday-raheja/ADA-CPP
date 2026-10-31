// Topic: B-Tree Deletion (Leaf & Internal Key Removal Demo)
// Description: Demonstrates removing keys from a B-Tree node while keeping keys sorted.
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    vector<int> nodeKeys = {5, 10, 15, 20, 25};
    auto it = find(nodeKeys.begin(), nodeKeys.end(), 15);
    if (it != nodeKeys.end()) nodeKeys.erase(it);
    cout << "B-Tree node after deleting 15: ";
    for (int k : nodeKeys) cout << k << " ";
    cout << endl;
    return 0;
}
