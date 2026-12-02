#include "PNGParser.h"

#include <cstdint>
#include <string>
#include <vector>
#include <fstream>

#include "src/logger/Logger.h"
#include "src/util/Util.h"

namespace PNGParser
{
    constexpr uint8_t scale4B = 17;
    constexpr uint8_t scale2B = 85;
    constexpr uint8_t scale1B = 255;

    bool isValidPng(const std::vector<unsigned char>& signature)
    {
        unsigned char pngSignature[8]{137, 80, 78, 71, 13, 10, 26, 10};

        if (signature.size() != 8)
        {
            return false;
        }

        for (int i = 0; i < 8; i++)
        {
            if (signature[i] != pngSignature[i]) return false;
        }

        return true;
    }

    static uint32_t intFromBytes(std::vector<uint8_t>& vec, uint32_t offset = 0)
    {
        return (vec[0 + offset] << 24 | vec[1 + offset] << 16 | vec[2 + offset] << 8 | vec[3 + offset]);
    }

    static uint32_t calcCRC(const std::vector<char>& type, const std::vector<uint8_t>& data)
    {
        uint32_t crc = 0xFFFFFFFF;

        for (int i = 0; i < 4; i++)
        {
            uint8_t byte = type[i];

            crc = crc ^ byte;
            for (int j = 0; j < 8; j++)
            {
                if ((crc & 1) != 0)
                {
                    crc >>= 1;
                    crc ^= 0xEDB88320;
                }else
                {
                    crc >>= 1;
                }
            }
        }

        for (unsigned char byte : data)
        {
            crc = crc ^ byte;
            for (int j = 0; j < 8; j++)
            {
                if ((crc & 1) != 0)
                {
                    crc >>= 1;
                    crc ^= 0xEDB88320;
                }else
                {
                    crc >>= 1;
                }
            }
        }

        return crc ^ 0xFFFFFFFF;
    }

    void parseChunk(std::ifstream& in, PngChunkData* chunkData)
    {
        std::vector<uint8_t> length(4);
        in.read(reinterpret_cast<char*>(length.data()), 4);
        uint32_t chunkLength = intFromBytes(length);

        if (!in)
        {
            Logger::error("parseChunk(): Unexpected EOF after length.");
            throw std::runtime_error("parseChunk(): Unexpected EOF.");
        }

        std::vector<char> type(4);
        in.read(type.data(), 4);
        chunkData->type = std::string(type.begin(), type.end());

        if (!in)
        {
            Logger::error("parseChunk(): Unexpected EOF after type.");
            throw std::runtime_error("parseChunk(): Unexpected EOF.");
        }

        chunkData->data.resize(chunkLength);
        in.read(reinterpret_cast<char*>(chunkData->data.data()), chunkLength);

        if (!in)
        {
            Logger::error("parseChunk(): Unexpected EOF after data.");
            throw std::runtime_error("parseChunk(): Unexpected EOF.");
        }

        std::vector<uint8_t> check(4);
        in.read(reinterpret_cast<char*>(check.data()), 4);
        if (intFromBytes(check) != calcCRC(type, chunkData->data))
        {
            Logger::error("PNG Parser CRC mismatch.");
            throw std::runtime_error("PNG Parser CRC mismatch.");
        }
    }

    void fetchHeaderInfo(PngChunkData& chunkData, HeaderInfo* headerInfo)
    {
        uint32_t width = intFromBytes(chunkData.data);
        uint32_t height = intFromBytes(chunkData.data, 4);

        headerInfo->width = width;
        headerInfo->height = height;
        headerInfo->bitDepth = chunkData.data[8];
        headerInfo->colorType = chunkData.data[9];
        headerInfo->interlace = chunkData.data[12];
    }

    struct Color
    {
        uint8_t r;
        uint8_t g;
        uint8_t b;
        uint8_t a;
    };

    std::vector<uint8_t> toRGBA8(const std::vector<uint8_t>& imageData, uint8_t colorType, uint8_t bitDepth, size_t width, size_t height, const std::vector<uint8_t>& plteData, const std::vector<uint8_t>& trnsData)
    {
        std::vector<uint8_t> out;

        std::vector<Color> paletteColors;

        bool hasGrayTrnsKey = false;
        uint16_t trnsKeyGray = 0;

        bool hasRGBTransKey = false;
        uint16_t trnsKeyR = 0;
        uint16_t trnsKeyG = 0;
        uint16_t trnsKeyB = 0;

        if (colorType == 0)
        {
            if (!trnsData.empty() && trnsData.size() == 2)
            {
                if (bitDepth == 16)
                {
                    trnsKeyGray = trnsData[0] << 8 | trnsData[1];
                    hasGrayTrnsKey = true;
                }else
                {
                    trnsKeyGray = trnsData[1];
                    hasGrayTrnsKey = true;
                }
            }else if (!trnsData.empty())
            {
                Logger::error("Invalid tRNS data.");
                throw std::runtime_error("Invalid tRNS data.");
            }
        }else if (colorType == 2)
        {
            if (!trnsData.empty() && trnsData.size() == 6)
            {
                if (bitDepth == 16)
                {
                    trnsKeyR = trnsData[0] << 8 | trnsData[1];
                    trnsKeyG = trnsData[2] << 8 | trnsData[3];
                    trnsKeyB = trnsData[4] << 8 | trnsData[5];
                    hasRGBTransKey = true;
                }else
                {
                    trnsKeyR = trnsData[1];
                    trnsKeyG = trnsData[3];
                    trnsKeyB = trnsData[5];
                    hasRGBTransKey = true;
                }
            }else if (!trnsData.empty())
            {
                Logger::error("Invalid tRNS data.");
                throw std::runtime_error("Invalid tRNS data.");
            }
        }else if (colorType == 3)
        {
            if (plteData.empty())
            {
                Logger::error("Empty palette during palette mode.");
                throw std::runtime_error("Empty palette during palette mode.");
            }

            paletteColors.resize(plteData.size() / 3);

            for (size_t i = 0; i < paletteColors.size(); i++)
            {
                paletteColors[i].r = plteData[3*i + 0];
                paletteColors[i].g = plteData[3*i + 1];
                paletteColors[i].b = plteData[3*i + 2];
                paletteColors[i].a = i >= trnsData.size() ? 255 : trnsData[i];
            }
        }

        int rowBytes = (width * bitDepth + 7) / 8;

        for (int row = 0; row < height; row++)
        {
            for (int col = 0; col < width; col++)
            {
                if (colorType == 0)
                {
                    if (bitDepth == 16)
                    {
                        int i = row * width + col;

                        out.push_back(imageData[i*2]);
                        out.push_back(imageData[i*2]);
                        out.push_back(imageData[i*2]);

                        if (hasGrayTrnsKey && (imageData[i*2] << 8 | imageData[i*2+1]) == trnsKeyGray)
                        {
                            out.push_back(0);
                        }else
                        {
                            out.push_back(255);
                        }
                    }else if (bitDepth == 8)
                    {
                        int i = row * width + col;

                        out.push_back(imageData[i]);
                        out.push_back(imageData[i]);
                        out.push_back(imageData[i]);

                        if (hasGrayTrnsKey && imageData[i] == trnsKeyGray)
                        {
                            out.push_back(0);
                        }else
                        {
                            out.push_back(255);
                        }
                    }else if (bitDepth < 8)
                    {
                        int bitOffs = col * bitDepth;

                        int index = row * rowBytes + bitOffs / 8;
                        int shift = 8 - bitDepth - (bitOffs % 8);
                        int mask = (1 << bitDepth) - 1;

                        int value = (imageData[index] >> shift) & mask;
                        int scale = 255/mask;
                        int pixel = value * scale;

                        out.push_back(pixel);
                        out.push_back(pixel);
                        out.push_back(pixel);

                        if (hasGrayTrnsKey && value == trnsKeyGray)
                        {
                            out.push_back(0);
                        }else
                        {
                            out.push_back(255);
                        }
                    }
                }else if (colorType == 2)
                {
                    if (bitDepth == 16)
                    {
                        int i = 3 * (row * width + col);

                        out.push_back(imageData[2 * (i + 0)]);
                        out.push_back(imageData[2 * (i + 1)]);
                        out.push_back(imageData[2 * (i + 2)]);

                        if (hasRGBTransKey && (imageData[i*2] << 8 | imageData[i*2+1]) == trnsKeyR &&
                            (imageData[(i+1)*2] << 8 | imageData[(i+1)*2+1]) == trnsKeyG &&
                            (imageData[(i+2)*2] << 8 | imageData[(i+2)*2+1]) == trnsKeyB)
                        {
                            out.push_back(0);
                        }else
                        {
                            out.push_back(255);
                        }
                    }else if (bitDepth == 8)
                    {
                        int i = 3 * (row * width + col);

                        out.push_back(imageData[i + 0]);
                        out.push_back(imageData[i + 1]);
                        out.push_back(imageData[i + 2]);

                        if (hasRGBTransKey && imageData[i] == trnsKeyR &&
                            imageData[i + 1] == trnsKeyG &&
                            imageData[i + 2] == trnsKeyB)
                        {
                            out.push_back(0);
                        }else
                        {
                            out.push_back(255);
                        }
                    }else
                    {
                        Logger::error("Invalid bit depth.");
                        throw std::runtime_error("Invalid bit depth.");
                    }
                }else if (colorType == 3)
                {
                    int bitOffs = col * bitDepth;

                    int index = row * rowBytes + bitOffs / 8;
                    int shift = 8 - bitDepth - (bitOffs % 8);
                    int mask = (1 << bitDepth) - 1;

                    int value = (imageData[index] >> shift) & mask;

                    if (value >= paletteColors.size())
                    {
                        Logger::error("Invalid PNG file. Palette index out of range.");
                        throw std::runtime_error("Invalid PNG file. Palette index out of range.");
                    }

                    out.push_back(paletteColors[value].r);
                    out.push_back(paletteColors[value].g);
                    out.push_back(paletteColors[value].b);
                    out.push_back(paletteColors[value].a);
                }else if (colorType == 4)
                {
                    if (bitDepth == 16)
                    {
                        int i = 2 * (row * width + col);

                        out.push_back(imageData[i*2]);
                        out.push_back(imageData[i*2]);
                        out.push_back(imageData[i*2]);
                        out.push_back(imageData[(i+1)*2]);
                    }else if (bitDepth == 8)
                    {
                        int i = 2 * (row * width + col);

                        out.push_back(imageData[i]);
                        out.push_back(imageData[i]);
                        out.push_back(imageData[i]);
                        out.push_back(imageData[i+1]);
                    }else
                    {
                        Logger::error("Invalid bit depth.");
                        throw std::runtime_error("Invalid bit depth.");
                    }
                }else if (colorType == 6)
                {
                    if (bitDepth == 16)
                    {
                        int i = 4 * (row * width + col);

                        out.push_back(imageData[(i+0)*2]);
                        out.push_back(imageData[(i+1)*2]);
                        out.push_back(imageData[(i+2)*2]);
                        out.push_back(imageData[(i+3)*2]);
                    }else if (bitDepth == 8)
                    {
                        int i = 4 * (row * width + col);

                        out.push_back(imageData[i+0]);
                        out.push_back(imageData[i+1]);
                        out.push_back(imageData[i+2]);
                        out.push_back(imageData[i+3]);
                    }else
                    {
                        Logger::error("Invalid bit depth.");
                        throw std::runtime_error("Invalid bit depth.");
                    }
                }else
                {
                    Logger::error("Invalid color type.");
                    throw std::runtime_error("Invalid color type.");
                }
            }
        }

        return out;
    }
}
