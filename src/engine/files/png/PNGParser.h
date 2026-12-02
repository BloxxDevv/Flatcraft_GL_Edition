#ifndef FLATCRAFT_PNGPARSER_H
#define FLATCRAFT_PNGPARSER_H

#include <cstdint>
#include <string>
#include <vector>
#include <fstream>

struct PngChunkData
{
    std::string type;
    std::vector<uint8_t> data;
};

struct HeaderInfo
{
    uint32_t width;
    uint32_t height;
    uint8_t bitDepth;
    uint8_t colorType;
    uint8_t interlace;
};

namespace PNGParser
{
    bool isValidPng(const std::vector<unsigned char>& signature);
    void parseChunk(std::ifstream& in, PngChunkData* chunkData);
    void fetchHeaderInfo(PngChunkData& chunkData, HeaderInfo* headerInfo);
    std::vector<uint8_t> toRGBA8(const std::vector<uint8_t>& imageData, uint8_t colorType, uint8_t bitDepth, size_t width, size_t height, const std::vector<uint8_t>& plteData, const std::vector<uint8_t>& trnsData);
}


#endif
