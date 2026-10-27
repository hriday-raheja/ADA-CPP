// Topic: B-Tree Insertion (Minimum Degree t = 2)
// Description: Implements B-Tree insertion with proactive child splitting.
#include <iostream>
#include <vector>
using namespace std;

struct BNode {
    vector<int> keys;
    vector<BNode*> ch;
    bool leaf;
    BNode(bool l) : leaf(l) {}
};

class BTree {
    BNode* root;
    int t;

    void splitChild(BNode* x, int i) {
        BNode* y = x->ch[i];
        BNode* z = new BNode(y->leaf);
        z->keys.assign(y->keys.begin() + t, y->keys.end());
        int mid = y->keys[t - 1];
        y->keys.resize(t - 1);
        if (!y->leaf) {
            z->ch.assign(y->ch.begin() + t, y->ch.end());
            y->ch.resize(t);
        }
        x->ch.insert(x->ch.begin() + i + 1, z);
        x->keys.insert(x->keys.begin() + i, mid);
    }

    void insertNonFull(BNode* x, int k) {
        int i = static_cast<int>(x->keys.size()) - 1;
        if (x->leaf) {
            x->keys.push_back(0);
            while (i >= 0 && x->keys[i] > k) { x->keys[i + 1] = x->keys[i]; --i; }
            x->keys[i + 1] = k;
        } else {
            while (i >= 0 && x->keys[i] > k) --i;
            ++i;
            if (static_cast<int>(x->ch[i]->keys.size()) == 2 * t - 1) {
                splitChild(x, i);
                if (k > x->keys[i]) ++i;
            }
            insertNonFull(x->ch[i], k);
        }
    }

    void traverse(BNode* x) const {
        for (size_t i = 0; i < x->keys.size(); ++i) {
            if (!x->leaf) traverse(x->ch[i]);
            cout << x->keys[i] << " ";
        }
        if (!x->leaf) traverse(x->ch.back());
    }

public:
    BTree(int degree) : root(new BNode(true)), t(degree) {}
    void insert(int k) {
        if (static_cast<int>(root->keys.size()) == 2 * t - 1) {
            BNode* s = new BNode(false);
            s->ch.push_back(root);
            splitChild(s, 0);
            root = s;
        }
        insertNonFull(root, k);
    }
    void print() const { traverse(root); cout << endl; }
};

int main() {
    BTree bt(2);
    for (int k : {10, 20, 5, 6, 12, 30, 7, 17}) bt.insert(k);
    cout << "B-Tree Inorder: ";
    bt.print();
    return 0;
}
