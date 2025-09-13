#include "huffman.h"
#include <fstream>
#include <bitset>
#include <iostream>
#include <cstdlib>
using namespace std;

// Build Huffman tree using priority queue
Node* buildHuffmanTree(const map<char,int>& freqMap) {
    priority_queue<Node*, vector<Node*>, Compare> pq;
    for(auto &p: freqMap) pq.push(new Node(p.first, p.second));

    while(pq.size() > 1) {
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();
        Node* parent = new Node('\0', left->freq + right->freq);
        parent->left = left; parent->right = right;
        pq.push(parent);
    }
    return pq.top();
}

// Generate codes recursively
void generateCodes(Node* root, string str, map<char,string>& codes) {
    if(!root) return;
    if(!root->left && !root->right) codes[root->ch] = str;
    generateCodes(root->left, str+"0", codes);
    generateCodes(root->right,str+"1", codes);
}

// Free tree memory
void freeTree(Node* root) {
    if(!root) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

// Compress file
void compressFile(const char* input, const char* output) {
    ifstream fin(input, ios::binary);
    ofstream fout(output, ios::binary);
    if(!fin || !fout){ cerr<<"File error\n"; exit(1); }

    map<char,int> freq;
    char c;
    int total_chars = 0;
    while(fin.get(c)) { freq[c]++; total_chars++; }

    Node* root = buildHuffmanTree(freq);
    map<char,string> codes;
    generateCodes(root,"",codes);

    int unique = freq.size();
    fout.write((char*)&unique,sizeof(int));
    for(auto &p: freq){
        fout.write(&p.first,1);
        fout.write((char*)&p.second,sizeof(int));
    }

    fout.write((char*)&total_chars,sizeof(int));

    fin.clear(); fin.seekg(0);  
    string buffer;
    while(fin.get(c)) buffer += codes[c];

    unsigned char byte = 0;
    int count = 0;
    for(char b: buffer){
        byte <<=1;
        if(b=='1') byte|=1;
        count++;
        if(count==8){ fout.put(byte); byte=0; count=0; }
    }
    if(count>0){ byte <<= (8-count); fout.put(byte); }

    fin.close(); fout.close();
    freeTree(root);
}


// Decompress file
void decompressFile(const char* input, const char* output) {
    ifstream fin(input, ios::binary);
    ofstream fout(output, ios::binary);
    if(!fin || !fout){ cerr<<"File error\n"; exit(1); }

    int unique;
    fin.read((char*)&unique,sizeof(int));
    map<char,int> freq;
    for(int i=0;i<unique;i++){
        char ch; int f;
        fin.read(&ch,1);
        fin.read((char*)&f,sizeof(int));
        freq[ch]=f;
    }

    int total_chars;
    fin.read((char*)&total_chars,sizeof(int));

    Node* root = buildHuffmanTree(freq);

    string bits;
    char byte;
    while(fin.get(byte)){
        bitset<8> b(byte);
        bits += b.to_string();
    }

    Node* node = root;
    int written = 0;
    for(char bit: bits){
        if(bit=='0') node = node->left;
        else node = node->right;

        if(!node->left && !node->right){
            if(written < total_chars){
                fout.put(node->ch);
                written++;
            }
            node = root;
            if(written >= total_chars) 
                break;
        }
    }

    fin.close(); fout.close();
    freeTree(root);
}

