#include "Huffman.h"

#include <stdexcept>

#include "src/util/Util.h"

Huffman::Huffman(const std::vector<uint8_t>& lengths)
{
    this->lengths = lengths;
    buildHuffmanCodes();
    this->ready = true;
}

void Huffman::buildHuffmanCodes()
{
    codes.resize(lengths.size());

    uint16_t filledCount = 0;
    uint16_t currentCode = 0;

    for (int len = 1; len < 16; len++)
    {
        currentCode = currentCode << 1;

        for (uint16_t i = 0; i < lengths.size(); i++)
        {
            if (lengths[i] == len)
            {
                codes[i] = currentCode;
                currentCode++;
                filledCount++;
            }
        }
    }
}

uint16_t Huffman::decodeSymbol(BitReader& bitReader) const
{
    if (!this->ready)
    {
        Logger::error("Huffman code tables not built.");
        throw std::runtime_error("Huffman code tables not built.");
    }

    uint32_t code = 0;

    for (int i = 1; i <= 15; i++)
    {
        code = (code << 1) + bitReader.readBits(1);

        for (int j = 0; j < lengths.size(); j++)
        {
            if (lengths[j] == i && codes[j] == code)
            {
                return j;
            }
        }
    }

    Logger::error("Invalid Huffman Data");
    throw std::runtime_error("Invalid Huffman Data");
}

bool Huffman::isReady() const
{
    return this->ready;
}
