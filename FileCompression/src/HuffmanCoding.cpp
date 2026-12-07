
#include "HuffmanCoding.h"

#include <iostream>
#include <fstream>
#include <queue>
#include <vector>
#include <array>
#include <cstdint>

using namespace std;

// Each node represents a character or a combination of characters.
struct Node {
    unsigned char ch;
    uint64_t frequency;
    Node* left;
    Node* right;

    Node(unsigned char c, uint64_t f) {
        ch = c;
        frequency = f;
        left = NULL;
        right = NULL;
    }
};

// Priority queue comparator: lowest frequency gets highest priority.
struct Compare {
    bool operator()(Node* a, Node* b) {
        return a->frequency > b->frequency;
    }
};

// Free dynamically allocated tree nodes.
void deleteTree(Node* root) {
    if (root == NULL) return;

    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

// Build the Huffman tree.
Node* buildTree(const array<uint64_t, 256>& freq) {

    priority_queue<Node*, vector<Node*>, Compare> pq;

    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            pq.push(new Node((unsigned char)i, freq[i]));
        }
    }

    if (pq.empty()) return NULL;

    while (pq.size() > 1) {

        Node* left = pq.top();
        pq.pop();

        Node* right = pq.top();
        pq.pop();

        Node* parent = new Node(
            0, left->frequency + right->frequency
        );

        parent->left = left;
        parent->right = right;

        pq.push(parent);
    }

    return pq.top();
}

// Generate binary codes for each character.
void generateCodes(Node* root, string code,
                  array<string, 256>& codes) {

    if (root == NULL) return;

    if (root->left == NULL && root->right == NULL) {
        codes[root->ch] = code.empty() ? "0" : code;
        return;
    }

    generateCodes(root->left, code + "0", codes);
    generateCodes(root->right, code + "1", codes);
}

void HuffmanCoding::compressFile(
    const string& inputFile,
    const string& outputFile) {

    ifstream input(inputFile.c_str(), ios::binary);

    if (!input) {
        cout << "Cannot open input file.\n";
        return;
    }

    array<uint64_t, 256> freq = {};
    vector<unsigned char> data;

    char ch;

    while (input.get(ch)) {
        unsigned char value = (unsigned char)ch;
        freq[value]++;
        data.push_back(value);
    }

    input.close();

    Node* root = buildTree(freq);

    array<string, 256> codes;
    generateCodes(root, "", codes);

    ofstream output(outputFile.c_str(), ios::binary);

    if (!output) {
        cout << "Cannot create compressed file.\n";
        deleteTree(root);
        return;
    }

    // Store character frequencies as the file header.
    // Count unique characters.
uint16_t uniqueCount = 0;

for (int i = 0; i < 256; i++) {
    if (freq[i] > 0) {
        uniqueCount++;
    }
}

        // Store number of unique characters.
        output.write(
            reinterpret_cast<const char*>(&uniqueCount),
            sizeof(uniqueCount)
        );

        // Store only characters that exist and their frequencies.
        for (int i = 0; i < 256; i++) {

            if (freq[i] > 0) {

                unsigned char character = (unsigned char)i;

                output.write(
                    reinterpret_cast<const char*>(&character),
                    sizeof(character)
                );

                output.write(
                    reinterpret_cast<const char*>(&freq[i]),
                    sizeof(freq[i])
                );
            }
        }

    // Write encoded bits into bytes.
    unsigned char buffer = 0;
    int bitCount = 0;

    for (size_t i = 0; i < data.size(); i++) {

        const string& code = codes[data[i]];

        for (size_t j = 0; j < code.size(); j++) {

            buffer = (buffer << 1) | (code[j] - '0');
            bitCount++;

            if (bitCount == 8) {
                output.put((char)buffer);
                buffer = 0;
                bitCount = 0;
            }
        }
    }

    // Write remaining bits, padding the unused positions with zeros.
    if (bitCount > 0) {
        buffer <<= (8 - bitCount);
        output.put((char)buffer);
    }

    output.close();

    deleteTree(root);

    ifstream original(inputFile.c_str(), ios::binary | ios::ate);
ifstream compressed(outputFile.c_str(), ios::binary | ios::ate);

double originalSize = (double)original.tellg();
double compressedSize = (double)compressed.tellg();

cout << "\nCompression completed!\n";
cout << "Original size: " << originalSize << " bytes\n";
cout << "Compressed size: " << compressedSize << " bytes\n";

if (originalSize > 0) {

    double savings =
        ((originalSize - compressedSize) / originalSize) * 100.0;

    cout << "Space saved: " << savings << "%\n";

    if (savings <= 0) {
        cout << "This file could not be compressed efficiently.\n";
    }
}

    original.close();
    compressed.close();
}

void HuffmanCoding::decompressFile(
    const string& inputFile,
    const string& outputFile) {

    ifstream input(inputFile.c_str(), ios::binary);

    if (!input) {
        cout << "Cannot open compressed file.\n";
        return;
    }

    // Read the frequency table.
    // Read the number of unique characters.
array<uint64_t, 256> freq = {};

uint16_t uniqueCount = 0;

input.read(
    reinterpret_cast<char*>(&uniqueCount),
    sizeof(uniqueCount)
);

if (!input || uniqueCount > 256) {
    cout << "Invalid compressed file.\n";
    return;
}

// Read only the stored characters and frequencies.
for (int i = 0; i < uniqueCount; i++) {

    unsigned char character;
    uint64_t frequency;

    input.read(
        reinterpret_cast<char*>(&character),
        sizeof(character)
    );

    input.read(
        reinterpret_cast<char*>(&frequency),
        sizeof(frequency)
    );

    if (!input || frequency == 0 || freq[character] != 0) {
        cout << "Invalid compressed file.\n";
        return;
    }

    freq[character] = frequency;
}

    if (!input) {
        cout << "Invalid compressed file.\n";
        return;
    }

    uint64_t originalSize = 0;

    for (int i = 0; i < 256; i++) {
        originalSize += freq[i];
    }

    Node* root = buildTree(freq);

    ofstream output(outputFile.c_str(), ios::binary);

    if (!output) {
        cout << "Cannot create output file.\n";
        deleteTree(root);
        return;
    }

    if (originalSize == 0) {
        output.close();
        deleteTree(root);
        cout << "\nDecompression completed! Empty file restored.\n";
        return;
    }

    // Special case: file contains only one unique character.
    if (root->left == NULL && root->right == NULL) {

        for (uint64_t i = 0; i < originalSize; i++) {
            output.put((char)root->ch);
        }

    } else {

        Node* current = root;
        uint64_t decoded = 0;
        unsigned char byte;

        while (decoded < originalSize && input.get((char&)byte)) {

            for (int bit = 7; bit >= 0 && decoded < originalSize; bit--) {

                if ((byte >> bit) & 1) {
                    current = current->right;
                } else {
                    current = current->left;
                }

                if (current->left == NULL &&
                    current->right == NULL) {

                    output.put((char)current->ch);
                    decoded++;
                    current = root;
                }
            }
        }

        if (decoded != originalSize) {
            cout << "Warning: compressed data may be incomplete.\n";
        }
    }

    output.close();
    input.close();

    deleteTree(root);

    cout << "\nDecompression completed!\n";
    cout << "Restored file: " << outputFile << endl;
}
