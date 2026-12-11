#include "Huffman.h"
#include <queue>
#include <algorithm>
#include <iostream>

using namespace std;

Node::Node(char c, int f) {
    ch = c;
    freq = f;
    left = right = nullptr;
}

bool Compare::operator()(Node* a, Node* b) {
    if (a->freq == b->freq)
        return a->ch > b->ch;
    return a->freq > b->freq;
}

// Build Huffman Tree
Node* buildTree(unordered_map<char,int>& freq) {
    priority_queue<Node*, vector<Node*>, Compare> pq;

    vector<pair<char,int>> freqVec(freq.begin(), freq.end());
    sort(freqVec.begin(), freqVec.end());

    for (auto &p : freqVec)
        pq.push(new Node(p.first, p.second));

    while (pq.size() > 1) {
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();
        Node* parent = new Node('\0', left->freq + right->freq);
        parent->left = left;
        parent->right = right;
        pq.push(parent);
    }

    return pq.top();
}

// Generate Huffman Codes
void generateCodes(Node* root, string code, unordered_map<char, string>& huffman) {
    if (root == nullptr) return;

    if (root->left == nullptr && root->right == nullptr) {
        if(code == "") code = "0";
        huffman[root->ch] = code;
        return;
    }

    generateCodes(root->left, code + "0", huffman);
    generateCodes(root->right, code + "1", huffman);
}

// Pack bits into bytes
vector<unsigned char> packBits(const string &bits)
{
    vector<unsigned char> bytes;
    unsigned char current = 0;
    int count = 0;

    for (char b : bits)
    {
        current = current << 1;
        if (b == '1')
            current = current | 1;
        count++;

        if (count == 8)
        {
            bytes.push_back(current);
            current = 0;
            count = 0;
        }
    }

    if (count > 0)
    {
        current = current << (8 - count);
        bytes.push_back(current);
    }

    return bytes;
}

// Decode
void decode(Node* root, vector<unsigned char>& data, int bitLength, ofstream &out) {
    Node* curr = root;
    int count = 0;
    for (unsigned char byte : data) {
        for (int i = 7; i >= 0 && count < bitLength; i--) {
            int bit = (byte >> i) & 1;
            curr = bit ? curr->right : curr->left;
            if (!curr->left && !curr->right) {
                out << curr->ch;
                curr = root;
            }
            count++;
        }
    }
}

// Optional: free memory
void freeTree(Node* root) {
    if(!root) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}
