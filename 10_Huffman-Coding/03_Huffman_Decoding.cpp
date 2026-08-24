// Topic: Huffman Decoding
// Description: Decodes a Huffman-encoded bitstring back to plaintext using the tree.
#include <iostream>
#include <string>
using namespace std;

struct Node {
    char c;
    Node *l = nullptr, *r = nullptr;
    Node(char ch, Node* left = nullptr, Node* right = nullptr) : c(ch), l(left), r(right) {}
};

string decode(Node* root, const string& bits) {
    string out;
    Node* cur = root;
    for (char b : bits) {
        cur = (b == '0') ? cur->l : cur->r;
        if (!cur->l && !cur->r) {
            out += cur->c;
            cur = root;
        }
    }
    return out;
}

int main() {
    // Tree: 'A' -> 0, 'B' -> 10, 'C' -> 11
    Node* root = new Node('\0', new Node('A'), new Node('\0', new Node('B'), new Node('C')));
    string bits = "010110";
    cout << "Decoded '" << bits << "' -> " << decode(root, bits) << endl;
    return 0;
}
