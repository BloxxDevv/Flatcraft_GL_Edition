#include "Inflater.h"

#include <format>
#include <stdexcept>

#include "BitReader.h"
#include "Huffman.h"
#include "src/logger/Logger.h"
#include "src/util/Util.h"

namespace Inflater
{
    static Huffman fixedLengthHuffman;
    static Huffman fixedDistHuffman;

    uint32_t a = 1;
    uint32_t b = 0;

    const uint16_t lengthBase[29] = {
        3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,31,35,43,51,59,67,83,99,115,131,163,195,227,258
    };

    const uint8_t lengthExtra[29] = {
        0,0,0,0,0,0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,4,4,4,4,5,5,5,5,0
    };

    const uint16_t distanceBase[30] = {
        1,2,3,4,5,7,9,13,17,25,33,49,65,97,129,193,257,385,513,769,1025,1537,2049,3073,4097,6145,8193,12289,16385,24577
    };

    const uint8_t distanceExtra[30] = {
        0,0,0,0,1,1,2,2,3,3,4,4,5,5,6,6,7,7,8,8,9,9,10,10,11,11,12,12,13,13
    };

    const uint8_t hclenOrder[19] = {
        16,17,18,0,8,7,9,6,10,5,11,4,12,3,13,2,14,1,15
    };

    static void buildHuffmanTables()
    {
        std::vector<uint8_t> lengths;

        for (uint16_t i = 0; i < 288; i++)
        {
            if (i < 144)
            {
                lengths.push_back(8);
            }else if (i < 256)
            {
                lengths.push_back(9);
            }else if (i < 280)
            {
                lengths.push_back(7);
            }else
            {
                lengths.push_back(8);
            }
        }

        std::vector<uint8_t> distances;

        for (uint16_t i = 0; i < 30; i++)
        {
            distances.push_back(5);
        }

        fixedLengthHuffman = Huffman(lengths);
        fixedDistHuffman = Huffman(distances);
    }

    static void incChecksums(const uint32_t bits)
    {
        a += bits;
        b += a;
        a %= 65521;
        b %= 65521;
    }

    static void applyHuffman(std::vector<uint8_t>& result, BitReader& bitReader, const Huffman& lengthHuffman, const Huffman& distHuffman)
    {
        for (uint16_t currentSymbolIndex = lengthHuffman.decodeSymbol(bitReader); currentSymbolIndex != 256; currentSymbolIndex = lengthHuffman.decodeSymbol(bitReader))
        {
            if (currentSymbolIndex < 256)
            {
                incChecksums(currentSymbolIndex);
                result.push_back(currentSymbolIndex);
            }else if (currentSymbolIndex > 285)
            {
                Logger::error("Invalid Symbol Index");
                throw std::runtime_error("Invalid Symbol Index");
            }else
            {
                uint8_t lengthIndex = currentSymbolIndex - 257;
                uint16_t lengthB = lengthBase[lengthIndex];
                uint8_t lengthExtraBits = lengthExtra[lengthIndex];
                uint16_t lengthE = bitReader.readBits(lengthExtraBits);
                uint16_t length = lengthB + lengthE;

                uint16_t distIndex = distHuffman.decodeSymbol(bitReader);

                if (distIndex >= 30)
                {
                    Logger::error("Invalid distance index.");
                    throw std::runtime_error("Invalid distance index.");
                }

                uint16_t distB = distanceBase[distIndex];
                uint8_t distExtraBits = distanceExtra[distIndex];
                uint16_t distE = bitReader.readBits(distExtraBits);
                uint16_t distance = distB + distE;

                if (distance > result.size())
                {
                    Logger::error("Distance higher than the read data.");
                    throw std::runtime_error("Distance higher than the read data.");
                }

                for (int i = 0; i < length; i++)
                {
                    uint8_t bits = result[result.size() - distance];

                    incChecksums(bits);

                    result.push_back(bits);
                }
            }
        }
    }

    static void fillDynamicLengthArray(BitReader& bitReader, const Huffman& hcHuffman, std::vector<uint8_t>& lengths)
    {
        uint16_t helperCode = hcHuffman.decodeSymbol(bitReader);

        if (helperCode < 16)
        {
            lengths.push_back(helperCode);
        }

        if (helperCode == 16)
        {
            uint8_t count = 3 + bitReader.readBits(2);
            uint8_t prev = lengths[lengths.size() - 1];

            for (uint8_t i = 0; i < count; i++)
            {
                lengths.push_back(prev);
            }
        }

        if (helperCode == 17)
        {
            uint8_t count = 3 + bitReader.readBits(3);

            for (uint8_t i = 0; i < count; i++)
            {
                lengths.push_back(0);
            }
        }

        if (helperCode == 18)
        {
            uint8_t count = 11 + bitReader.readBits(7);

            for (uint8_t i = 0; i < count; i++)
            {
                lengths.push_back(0);
            }
        }
    }

    static uint32_t intFromBytes(std::vector<uint8_t>& vec, uint32_t offset = 0)
    {
        return (vec[0 + offset] << 24 | vec[1 + offset] << 16 | vec[2 + offset] << 8 | vec[3 + offset]);
    }

    std::vector<uint8_t> inflate(const std::vector<uint8_t>& inputData)
    {
        if (inputData.size() <= 6)
        {
            Logger::error("Inflater::inflate(): Corrupted file data.");
            throw std::runtime_error("Inflater::inflate(): Corrupted file data.");
        }

        std::vector<uint8_t> result;

        uint8_t deflateCheck = inputData[0] & 0xF;
        if (deflateCheck != 8)
        {
            Logger::error("Inflater::inflate(): Invalid file compression type.");
            throw std::runtime_error("Inflater::inflate(): Invalid file compression type.");
        }

        uint16_t headerNum = inputData[0] << 8 | inputData[1];
        if ((headerNum % 31) != 0)
        {
            Logger::error("Inflater::inflate(): Invalid header number.");
            throw std::runtime_error("Inflater::inflate(): Invalid header number.");
        }

        if ((inputData[1] & 0x20) != 0)
        {
            Logger::error("Inflater::inflate(): Dictionary bit not 0.");
            throw std::runtime_error("Inflater::inflate(): Dictionary bit not 0.");
        }

        a = 1;
        b = 0;

        std::vector<uint8_t> bitData;
        bitData.insert(bitData.end(), inputData.begin() + 2, inputData.end() - 4);

        BitReader bitReader(bitData);

        if (!fixedLengthHuffman.isReady() || !fixedDistHuffman.isReady())
        {
            buildHuffmanTables();
        }

        bool isFinal = false;

        while (!isFinal)
        {
            isFinal = bitReader.readBits(1);
            uint8_t type = bitReader.readBits(2);

            if (type >= 3)
            {
                Logger::error("Invalid Zlib BTYPE");
                throw std::runtime_error("Invalid Zlib BTYPE");
            }

            if (type == 0)
            {
                bitReader.alignToByte();
                uint16_t len = bitReader.readBits(16);
                uint16_t nlen = bitReader.readBits(16);

                if ((len ^ 0xFFFF) != nlen)
                {
                    Logger::error("Corrupted Stored Block");
                    throw std::runtime_error("Corrupted Stored Block");
                }

                for (uint16_t i = 0; i < len; i++)
                {
                    uint32_t bits = bitReader.readBits(8);

                    incChecksums(bits);

                    result.push_back(bits);
                }
            }else if (type == 1)
            {
                applyHuffman(result, bitReader, fixedLengthHuffman, fixedDistHuffman);
            }else if (type == 2)
            {
                uint8_t hlit = bitReader.readBits(5);
                uint8_t hdist = bitReader.readBits(5);
                uint8_t hclen = bitReader.readBits(4);

                if (hlit + 257 > 286)
                {
                    Logger::error("HLIT is too high");
                    throw std::runtime_error("HLIT is too high");
                }

                if (hdist + 1 > 30)
                {
                    Logger::error("HDIST is too high");
                    throw std::runtime_error("HDIST is too high");
                }

                std::vector<uint8_t> hcLengths(19);

                for (int i = 0; i < hclen + 4; i++)
                {
                    hcLengths[hclenOrder[i]] = bitReader.readBits(3);
                }

                Huffman hcHuffman(hcLengths);

                std::vector<uint8_t> dynamicLengths;
                size_t total = hlit + 257 + hdist + 1;

                while (dynamicLengths.size() < total)
                {
                    fillDynamicLengthArray(bitReader, hcHuffman, dynamicLengths);
                }

                if (dynamicLengths.size() > total)
                {
                    Logger::error("Dynamic Length Array is too high");
                    throw std::runtime_error("Dynamic Length Array is too high");
                }

                std::vector<uint8_t> hlLengths(dynamicLengths.begin(), dynamicLengths.begin() + 257 + hlit);
                std::vector<uint8_t> hdLengths(dynamicLengths.begin() + 257 + hlit, dynamicLengths.end());

                Huffman dynamicLengthHuffman(hlLengths);
                Huffman dynamicDistHuffman(hdLengths);

                applyHuffman(result, bitReader, dynamicLengthHuffman, dynamicDistHuffman);
            }
        }

        std::vector<uint8_t> checksumBytes;
        checksumBytes.insert(checksumBytes.end(), inputData.end()-4, inputData.end());

        uint32_t checksum = intFromBytes(checksumBytes);

        uint32_t ba = (b << 16) | a;

        if (checksum != ba)
        {
            Logger::error("Checksums do not match. File corrupted.");
            throw std::runtime_error("Checksums do not match. File corrupted.");
        }

        return result;
    }
}
