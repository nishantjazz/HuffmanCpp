# HuffmanCpp

A **C++ implementation of Huffman coding** for **lossless text file compression and decompression**.

---

## Features

* Lossless compression and decompression
* Works with any number of unique characters
* Stores frequency table and total characters in the compressed file
* Portable, STL-based C++ implementation

---

## Folder Structure

```
Huffman-Compression/
├── bin/                 # Executables and compressed files
├── src/                 # Source code
│   ├── main.cpp
│   ├── decompress.cpp
│   ├── huffman.cpp
│   └── huffman.h
├── examples/            # Sample files
│   ├── sample.txt
│   ├── sample-decomp.txt
│   └── sample-comp.spd
├── .gitignore
└── README.md
```

---

## Usage

### Compress

```bash
./bin/compress
# Input file: examples/sample.txt
# Output file: examples/sample-comp.spd
```

### Decompress

```bash
./bin/decompress
# Input file: examples/sample-comp.spd
# Output file: examples/sample-decomp.txt
```

### Verify

```bash
diff examples/sample.txt examples/sample-decomp.txt
# No output = files match exactly
```
