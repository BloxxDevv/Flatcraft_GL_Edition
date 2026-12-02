#ifndef FLATCRAFT_HUFFMAN_H
#define FLATCRAFT_HUFFMAN_H
#include <cstdint>
#include <vector>

#include "BitReader.h"

class Huffman
{
private:
    bool ready = false;
    std::vector<uint8_t> lengths;
    std::vector<uint16_t> codes;
    void buildHuffmanCodes();
public:
    Huffman() = default;
    Huffman(const std::vector<uint8_t>& lengths);
    uint16_t decodeSymbol(BitReader& bitReader) const;

    bool isReady() const;
};

#endif
