// Topic: Huffman String Encoding
// Description: Encodes an input text string into a compressed binary bitstring.
#include <iostream>
#include <map>
#include <queue>
#include <string>
using namespace std;

struct Node {
    char c; int f; Node *l, *r;
    Node(char c, int f, Node* l = nullptr, Node* r = nullptr) : c(c), f(f), l(l), r(r) {}
};
struct Cmp { bool operator()(Node* a, Node* b) const { return a->f > b->f; } };

void buildMap(Node* root, string code, map<char, string>& table) {
    if (!root) return;
    if (!root->l && !root->r) table[root->c] = code.empty() ? "0" : code;
    buildMap(root->l, code + "0", table);
    buildMap(root->r, code + "1", table);
}

int main() {
    string text = "huffman coding";
    map<char, int> freq;
    for (char ch : text) freq[ch]++;
    priority_queue<Node*, vector<Node*>, Cmp> pq;
    for (auto [c, f] : freq) pq.push(new Node(c, f));
    while (pq.size() > 1) {
        Node *l = pq.top(); pq.pop();
        Node *r = pq.top(); pq.pop();
        pq.push(new Node('\0', l->f + r->f, l, r));
    }
    map<char, string> codes;
    buildMap(pq.top(), "", codes);
    string encoded;
    for (char ch : text) encoded += codes[ch];
    cout << "Original bits: " << text.size() * 8 << ", Encoded bits: " << encoded.size() << endl;
    cout << "Encoded: " << encoded << endl;
    return 0;
}
