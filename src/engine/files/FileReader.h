#ifndef FLATCRAFT_FILEREADER_H
#define FLATCRAFT_FILEREADER_H

#include <cstdint>
#include <iostream>
#include <vector>

namespace  FileReader
{
    std::string readShaderFile(const char* path);
    std::vector<uint8_t> readPNG(const char* path, int* width, int* height);
}


#endif
