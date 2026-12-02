#ifndef FLATCRAFT_PNGFILTERHANDLER_H
#define FLATCRAFT_PNGFILTERHANDLER_H
#include <cstdint>
#include <vector>

namespace PngFilterHandler
{
    std::vector<uint8_t> unfilter(std::vector<uint8_t>& inflatedImageData, size_t stride, uint8_t bytesPerPixel);
}

#endif
