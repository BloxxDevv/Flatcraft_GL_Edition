#include "BitReader.h"

#include <stdexcept>

#include "src/logger/Logger.h"

BitReader::BitReader(const std::vector<uint8_t>& bitData)
{
    this->bitData = bitData;
}

uint32_t BitReader::readBits(uint8_t amount)
{
    if (amount == 0)
        return 0;

    if (amount > 32)
    {
        Logger::error("readBits(): Requested too many bits!");
        throw std::runtime_error("readBits(): Requested too many bits!");
    }

    uint32_t result = 0;

    for (int i = 0; i < amount; i++)
    {
        if (bitPos >= 8)
        {
            bitPos = 0;
            bytePos++;
        }

        if (bytePos == bitData.size())
        {
            Logger::error("readBits(): Reading too far!");
            throw std::runtime_error("readBits(): Tried do read past the end of data.");
        }

        result |= (bitData[bytePos] >> bitPos & 0x01u) << i;

        bitPos++;
    }

    if (bitPos >= 8)
    {
        bitPos = 0;
        bytePos++;
    }

    return result;
}

void BitReader::alignToByte()
{
    if (bitPos != 0)
    {
        bytePos++;
        bitPos = 0;
    }
}
