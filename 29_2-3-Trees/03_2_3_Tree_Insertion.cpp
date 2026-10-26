// Topic: 2-3 Tree Insertion
// Description: Inserts keys into a 2-3 tree with bottom-up node splitting.
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Node23 {
    vector<int> keys;
    vector<Node23*> ch;
    bool leaf() const { return ch.empty(); }
};

struct Split { int mid; Node23* right; };

Split* insertRec(Node23* node, int key) {
    if (node->leaf()) {
        node->keys.push_back(key);
        sort(node->keys.begin(), node->keys.end());
    } else {
        size_t i = 0;
        while (i < node->keys.size() && key > node->keys[i]) ++i;
        Split* sp = insertRec(node->ch[i], key);
        if (sp) {
            node->keys.insert(node->keys.begin() + i, sp->mid);
            node->ch.insert(node->ch.begin() + i + 1, sp->right);
            delete sp;
        }
    }
    if (node->keys.size() <= 2) return nullptr;
    Node23* right = new Node23{{node->keys[2]}, {}};
    if (!node->leaf()) {
        right->ch = {node->ch[2], node->ch[3]};
        node->ch.resize(2);
    }
    int mid = node->keys[1];
    node->keys.resize(1);
    return new Split{mid, right};
}

void inorder(Node23* n) {
    if (!n) return;
    for (size_t i = 0; i < n->keys.size(); ++i) {
        if (!n->leaf()) inorder(n->ch[i]);
        cout << n->keys[i] << " ";
    }
    if (!n->leaf()) inorder(n->ch.back());
}

int main() {
    Node23* root = new Node23{{}, {}};
    for (int k : {10, 20, 5, 15, 30, 25, 40}) {
        Split* sp = insertRec(root, k);
        if (sp) {
            root = new Node23{{sp->mid}, {root, sp->right}};
            delete sp;
        }
    }
    cout << "2-3 Tree Inorder: ";
    inorder(root);
    cout << endl;
    return 0;
}
