#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <vector>
#include <queue>
#include <map>
using namespace std;

struct Node {
    char ch;
    int freq;
    Node* left;
    Node* right;
    Node(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
};

// Compare for priority queue
struct Compare {
    bool operator()(Node* a, Node* b) {
        return a->freq > b->freq;
    }
};

// Build Huffman tree
Node* buildHuffmanTree(const map<char,int>& freqMap);

// Generate codes for each character
void generateCodes(Node* root, string str, map<char,string>& codes);

// Free memory
void freeTree(Node* root);

// Compress and decompress
void compressFile(const char* input, const char* output);
void decompressFile(const char* input, const char* output);

#endif
