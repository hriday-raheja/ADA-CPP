// Topic: Huffman Coding Tree
// Description: Builds an optimal prefix-free Huffman code table from character frequencies.
#include <iostream>
#include <queue>
#include <string>
#include <vector>
using namespace std;

struct HNode {
    char ch;
    int freq;
    HNode *left, *right;
    HNode(char c, int f, HNode* l = nullptr, HNode* r = nullptr)
        : ch(c), freq(f), left(l), right(r) {}
};

struct Cmp {
    bool operator()(HNode* a, HNode* b) const { return a->freq > b->freq; }
};

void printCodes(HNode* root, const string& code) {
    if (!root) return;
    if (!root->left && !root->right) cout << root->ch << ": " << code << endl;
    printCodes(root->left, code + "0");
    printCodes(root->right, code + "1");
}

int main() {
    vector<pair<char, int>> freq = {{'a', 5}, {'b', 9}, {'c', 12}, {'d', 13}, {'e', 16}, {'f', 45}};
    priority_queue<HNode*, vector<HNode*>, Cmp> pq;
    for (auto [c, f] : freq) pq.push(new HNode(c, f));
    while (pq.size() > 1) {
        HNode* l = pq.top(); pq.pop();
        HNode* r = pq.top(); pq.pop();
        pq.push(new HNode('\0', l->freq + r->freq, l, r));
    }
    printCodes(pq.top(), "");
    return 0;
}
