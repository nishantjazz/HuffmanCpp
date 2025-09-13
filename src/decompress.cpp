#include "huffman.h"
#include <iostream>
using namespace std;

int main() {
    string infile, outfile;
    cout<<"Enter compressed file: "; cin>>infile;
    cout<<"Enter output decompressed file: "; cin>>outfile;

    decompressFile(infile.c_str(), outfile.c_str());
    cout<<"Decompression completed.\n";
}
