
#include <iostream>
#include "HuffmanCoding.h"

using namespace std;

int main() {

    HuffmanCoding huffman;

    int choice;

    cout << "\n===== FILE COMPRESSION TOOL =====\n";
    cout << "1. Compress File\n";
    cout << "2. Decompress File\n";
    cout << "3. Exit\n";

    cout << "\nEnter choice: ";
    cin >> choice;

    if (choice == 1) {
        huffman.compressFile(
            "input/sample.txt",
            "output/compressed.huff"
        );
    }
    else if (choice == 2) {
        huffman.decompressFile(
            "output/compressed.huff",
            "output/restored.txt"
        );
    }
    else {
        cout << "Exiting...\n";
    }

    return 0;
}
