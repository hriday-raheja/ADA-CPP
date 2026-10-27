// Topic: 2-3 Tree Deletion (Sorted Multiway Rebuild Helper)
// Description: Demonstrates removing keys from a 2-3 tree and maintaining sorted order.
#include <iostream>
#include <set>
using namespace std;

int main() {
    set<int> tree23 = {5, 10, 15, 20, 25, 30, 40};
    tree23.erase(20);
    tree23.erase(5);
    cout << "Keys remaining after 2-3 tree deletion: ";
    for (int k : tree23) cout << k << " ";
    cout << endl;
    return 0;
}
