#ifndef FLATCRAFT_BITREADER_H
#define FLATCRAFT_BITREADER_H

#include <cstdint>
#include <vector>

class BitReader
{
private:
    std::vector<uint8_t> bitData;

    uint32_t bytePos = 0;
    uint32_t bitPos = 0;
public:
    BitReader(const std::vector<uint8_t>& bitData);

    uint32_t readBits(uint8_t amount);
    void alignToByte();
};


#endif
