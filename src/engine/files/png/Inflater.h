#ifndef FLATCRAFT_INFLATER_H
#define FLATCRAFT_INFLATER_H
#include <cstdint>
#include <vector>

namespace Inflater
{
    std::vector<uint8_t> inflate(const std::vector<uint8_t>& inputData);
}

#endif
