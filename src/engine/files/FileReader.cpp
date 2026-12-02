#include "FileReader.h"

#include <cstdint>

#include "src/logger/Logger.h"

#include <fstream>
#include <vector>

#include "png/Inflater.h"
#include "png/PngFilterHandler.h"
#include "png/PNGParser.h"
#include "src/util/Util.h"

namespace FileReader
{
    std::string readShaderFile(const char* path)
    {
        std::string out;
        std::string line;

        std::ifstream in(path);

        if (!in.is_open())
        {
            Logger::error("Could not open shader file");
            return "";
        }

        while (std::getline(in, line))
        {
            out += line + "\n";
        }

        in.close();
        return out;
    }

    namespace
    {

    }

    std::vector<uint8_t> readPNG(const char* path, int* width, int* height)
    {
        std::vector<uint8_t> data;
        std::ifstream in(path, std::ios::binary);

        if (!in.is_open())
        {
            Logger::error("readPNG(): Could not open or find PNG file.");
            throw std::runtime_error("readPNG(): Could not open or find PNG file.");
        }

        std::vector<uint8_t> signature(8);
        in.read(reinterpret_cast<char*>(signature.data()), 8);

        if (!PNGParser::isValidPng(signature))
        {
            Logger::error("readPng(): Received an invalid or non-PNG File.");
            throw std::runtime_error("readPng(): Invalid or non-PNG File.");
        }

        PngChunkData headerChunkData{};
        PNGParser::parseChunk(in, &headerChunkData);

        HeaderInfo headerInfo{};
        PNGParser::fetchHeaderInfo(headerChunkData, &headerInfo);

        int channels = 0;

        switch (headerInfo.colorType)
        {
        case 0:
            channels = 1;
            break;
        case 2:
            channels = 3;
            break;
        case 3:
            channels = 1;
            break;
        case 4:
            channels = 2;
            break;
        case 6:
            channels = 4;
            break;
        default:;
        }

        int bitsPerPixel = channels * headerInfo.bitDepth;
        size_t stride = (headerInfo.width * bitsPerPixel + 7) / 8;
        int bytesPerPixel = std::max(1, bitsPerPixel / 8);

        std::vector<uint8_t> rawImageData;
        std::vector<uint8_t> plteData;
        std::vector<uint8_t> trnsData;

        while (true)
        {
            PngChunkData pngChunkData{};
            PNGParser::parseChunk(in, &pngChunkData);

            if (pngChunkData.type == "IEND")
                break;

            if (pngChunkData.type == "PLTE")
            {
                plteData.insert(plteData.end(), pngChunkData.data.begin(), pngChunkData.data.end());
                continue;
            }

            if (pngChunkData.type == "tRNS")
            {
                trnsData.insert(trnsData.end(), pngChunkData.data.begin(), pngChunkData.data.end());
                continue;
            }

            if (pngChunkData.type != "IDAT")
                continue;

            rawImageData.insert(rawImageData.end(), pngChunkData.data.begin(), pngChunkData.data.end());
        }

        in.close();

        std::vector<uint8_t> rawInflatedImageData = Inflater::inflate(rawImageData);
        std::vector<uint8_t> rawUnfilteredImageData = PngFilterHandler::unfilter(rawInflatedImageData, stride, bytesPerPixel);
        std::vector<uint8_t> imageData = PNGParser::toRGBA8(rawUnfilteredImageData, headerInfo.colorType, headerInfo.bitDepth, headerInfo.width, headerInfo.height, plteData, trnsData);

        *width = headerInfo.width;
        *height = headerInfo.height;

        return imageData;
    }
}
