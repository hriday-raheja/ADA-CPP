// Topic: B-Tree Search
// Description: Searches keys across multi-key nodes of a B-Tree.
#include <iostream>
#include <vector>
using namespace std;

struct BNode {
    vector<int> keys;
    vector<BNode*> ch;
    bool leaf;
    BNode(bool l) : leaf(l) {}
};

bool searchBTree(BNode* x, int k) {
    size_t i = 0;
    while (i < x->keys.size() && k > x->keys[i]) ++i;
    if (i < x->keys.size() && x->keys[i] == k) return true;
    if (x->leaf) return false;
    return searchBTree(x->ch[i], k);
}

int main() {
    BNode* root = new BNode(false);
    root->keys = {20, 40};
    BNode* c0 = new BNode(true); c0->keys = {5, 10};
    BNode* c1 = new BNode(true); c1->keys = {25, 35};
    BNode* c2 = new BNode(true); c2->keys = {50, 60};
    root->ch = {c0, c1, c2};
    cout << "Search 35: " << (searchBTree(root, 35) ? "Found" : "Not Found") << endl;
    cout << "Search 45: " << (searchBTree(root, 45) ? "Found" : "Not Found") << endl;
    return 0;
}
