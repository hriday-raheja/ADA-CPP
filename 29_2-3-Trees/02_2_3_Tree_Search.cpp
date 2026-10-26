// Topic: 2-3 Tree Search
// Description: Searches keys in a 2-3 multiway search tree.
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Node23 {
    vector<int> keys;
    vector<Node23*> child;
    bool isLeaf() const { return child.empty(); }
};

bool search23(Node23* node, int target) {
    if (!node) return false;
    for (int k : node->keys) if (k == target) return true;
    if (node->isLeaf()) return false;
    size_t i = 0;
    while (i < node->keys.size() && target > node->keys[i]) ++i;
    return search23(node->child[i], target);
}

int main() {
    Node23* root = new Node23{{20}, {
        new Node23{{5, 10}, {}},
        new Node23{{30, 40}, {}}
    }};
    cout << "Search 10: " << (search23(root, 10) ? "Found" : "Not Found") << endl;
    cout << "Search 25: " << (search23(root, 25) ? "Found" : "Not Found") << endl;
    return 0;
}
