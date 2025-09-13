#include "huffman.h"
#include <iostream>
using namespace std;

int main() {
    string infile, outfile;
    cout<<"Enter input file to compress: "; cin>>infile;
    cout<<"Enter output compressed file: "; cin>>outfile;

    compressFile(infile.c_str(), outfile.c_str());
    cout<<"Compression completed.\n";
}
