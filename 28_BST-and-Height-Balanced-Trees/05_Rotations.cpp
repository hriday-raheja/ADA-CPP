// Topic: AVL Single & Double Rotations
// Description: Demonstrates LL, RR, LR, and RL rebalancing rotations.
#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    int k, h = 1;
    Node *l = nullptr, *r = nullptr;
    Node(int key) : k(key) {}
};

int ht(Node* n) { return n ? n->h : 0; }
void upd(Node* n) { n->h = 1 + max(ht(n->l), ht(n->r)); }

Node* rotateRight(Node* y) {
    Node* x = y->l; y->l = x->r; x->r = y;
    upd(y); upd(x); return x;
}
Node* rotateLeft(Node* x) {
    Node* y = x->r; x->r = y->l; y->l = x;
    upd(x); upd(y); return y;
}

int main() {
    Node* root = new Node(10);
    root->r = new Node(30); upd(root);
    root->r->l = new Node(20); upd(root->r); upd(root);
    // RL rotation
    root->r = rotateRight(root->r);
    root = rotateLeft(root);
    cout << "Balanced root after RL rotation: " << root->k << " (h=" << root->h << ")" << endl;
    return 0;
}
