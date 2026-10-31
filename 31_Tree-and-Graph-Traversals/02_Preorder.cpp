// Topic: Preorder Tree Traversal (NLR)
// Description: Performs recursive Preorder traversal on a binary tree.
#include <iostream>
using namespace std;

struct Node { int v; Node *l = nullptr, *r = nullptr; Node(int x) : v(x) {} };

void preorder(Node* n) { if (!n) return; cout << n->v << " "; preorder(n->l); preorder(n->r); }

int main() {
    Node* r = new Node(2); r->l = new Node(1); r->r = new Node(3);
    cout << "Preorder: "; preorder(r); cout << endl;
    return 0;
}
