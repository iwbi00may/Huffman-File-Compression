#ifndef HUFFMAN_H
#define HUFFMAN_H

#include "Node.h"
#include <unordered_map>
#include <vector>
#include <string>
#include <fstream>

using namespace std;

Node* buildTree(unordered_map<char,int>& freq);
void generateCodes(Node* root, string code, unordered_map<char, string>& huffman);
vector<unsigned char> packBits(const string &bits);
void decode(Node* root, vector<unsigned char>& data, int bitLength, ofstream &out);
void freeTree(Node* root);  // optional but good to free memory

#endif
