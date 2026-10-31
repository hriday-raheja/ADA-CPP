// Topic: Inorder Tree Traversal (LNR)
// Description: Performs recursive Inorder traversal on a binary tree.
#include <iostream>
using namespace std;

struct Node { int v; Node *l = nullptr, *r = nullptr; Node(int x) : v(x) {} };

void inorder(Node* n) { if (!n) return; inorder(n->l); cout << n->v << " "; inorder(n->r); }

int main() {
    Node* r = new Node(2); r->l = new Node(1); r->r = new Node(3);
    cout << "Inorder: "; inorder(r); cout << endl;
    return 0;
}
