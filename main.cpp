#include "Huffman.h"
#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <string>
#include<filesystem>
#include <cstdlib>
using namespace std;

string text;
Node *root;

// ================= COMPRESSION =================
void compression(){
    string filename;
    cout<<"\nEnter the file name :";
    cin>> filename;

    ifstream in(filename, ios::binary);
    if (!in){
        cout << "Unable to open file!";
        return;
    }
    text.assign((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
    in.close();

    unordered_map<char,int> freq;
    for(char c : text) freq[c]++;

    root = buildTree(freq);

    unordered_map<char,string> huffman;
    generateCodes(root, "", huffman);

    string encodedBits = "";
    for (char c : text) encodedBits += huffman[c];

    vector<unsigned char> compressed = packBits(encodedBits);

    ofstream out("compressed.bin", ios::binary);
    int size = freq.size();
    out.write((char*)&size, sizeof(size));

    for (auto &p : freq) {
        out.write(&p.first, sizeof(p.first));
        out.write((char*)&p.second, sizeof(p.second));
    }

    int bitLength = encodedBits.size();
    out.write((char*)&bitLength, sizeof(bitLength));

    for (unsigned char byte : compressed) out.write((char*)&byte, sizeof(byte));
    out.close();

    cout<<"\nCompression Done!\n";
}
int decompression(){
    // ================= DECOMPRESSION =================
    ifstream in2("compressed.bin", ios::binary);
    int mapSize;
    in2.read((char*)&mapSize, sizeof(mapSize));

    unordered_map<char,int> freq2;
    for (int i = 0; i < mapSize; i++) {
        char ch;
        int f;
        in2.read(&ch, sizeof(ch));
        in2.read((char*)&f, sizeof(f));
        freq2[ch] = f;
    }

    Node* root2 = buildTree(freq2);

    int bitLen;
    in2.read((char*)&bitLen, sizeof(bitLen));

    vector<unsigned char> data;
    unsigned char byte;
    while (in2.read((char*)&byte, sizeof(byte))) data.push_back(byte);
    in2.close();

    ofstream out2("output.txt", ios::binary);
    decode(root2, data, bitLen, out2);
    out2.close();

    cout << "Decompression Done! Check output.txt\n";

    // Free memory
    freeTree(root);
    freeTree(root2);

    return 0;
}

void compressionStat(){
    long long originalSize = text.size();
    long long compressedSize = filesystem::file_size("compressed.bin");

    if (originalSize == 0 || compressedSize == 0) {
        cout << "Cannot calculate compression ratio.";
        return;
    }

    cout<<"\nOriginal Sizes";
    cout<<"\nIn Bytes: " << originalSize << " bytes";
    cout<<"\nIn Bits: " << originalSize * 8 << " bits";

    cout<<"\n\nCompressed Sizes";
    cout<<"\nIn Bytes: " << compressedSize << " bytes";
    cout<<"\nIn Bits: " << compressedSize * 8 << " bits";

    double ratio = (double)originalSize / compressedSize;

    double saved = ((double)(originalSize - compressedSize)
                / originalSize) * 100;

    cout << "\n\nCompression Ratio: " << ratio;
    cout << "\nSpace Saved: " << saved << "%";
}
int main() {
    int ch;
    while(true)
    {
        system("cls");

        cout << "\t\t\t==========HUFFMAN FILE COMPRESSION AND DECOMPRESSION TOOL==========\n\n";
        cout << "1. SELECT FILE FOR COMPRESSION\n";
        cout << "2. COMPRESSION STATISTICS\n";
        cout << "3. DECOMPRESS THE FILE\n";
        cout << "4. EXIT\n\n";

        cout << "Enter Your Choice: ";
        cin >> ch;

        switch(ch)
        {
            case 1:
                compression();
                break;

            case 2:
                compressionStat();
                break;

            case 3:
                decompression();
                break;

            case 4:
                exit(0);

            default:
                cout << "Invalid Choice\n";
        }

        cout << "\nPress Enter to continue...";
        cin.ignore();
        cin.get();
    }
        return 0;
}
