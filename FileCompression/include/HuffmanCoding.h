#ifndef HUFFMAN_CODING_H
#define HUFFMAN_CODING_H

#include <string>

class HuffmanCoding {
public:
    void compressFile(const std::string& inputFile,
                      const std::string& outputFile);

    void decompressFile(const std::string& inputFile,
                        const std::string& outputFile);
};

#endif