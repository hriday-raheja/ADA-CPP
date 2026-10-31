// Topic: Postorder Tree Traversal (LRN)
// Description: Performs recursive Postorder traversal on a binary tree.
#include <iostream>
using namespace std;

struct Node { int v; Node *l = nullptr, *r = nullptr; Node(int x) : v(x) {} };

void postorder(Node* n) { if (!n) return; postorder(n->l); postorder(n->r); cout << n->v << " "; }

int main() {
    Node* r = new Node(2); r->l = new Node(1); r->r = new Node(3);
    cout << "Postorder: "; postorder(r); cout << endl;
    return 0;
}
