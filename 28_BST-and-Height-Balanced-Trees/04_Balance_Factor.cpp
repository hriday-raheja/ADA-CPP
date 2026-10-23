// Topic: AVL Balance Factor Calculation
// Description: Computes subtree heights and balance factors for every node in a binary tree.
#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    int key;
    Node *left = nullptr, *right = nullptr;
    Node(int k) : key(k) {}
};

int height(Node* n) { return n ? 1 + max(height(n->left), height(n->right)) : 0; }
int balanceFactor(Node* n) { return n ? height(n->left) - height(n->right) : 0; }

void printBF(Node* n) {
    if (!n) return;
    printBF(n->left);
    cout << "Node " << n->key << " -> BF = " << balanceFactor(n) << endl;
    printBF(n->right);
}

int main() {
    Node* root = new Node(30);
    root->left = new Node(20);
    root->left->left = new Node(10);
    printBF(root);
    return 0;
}
