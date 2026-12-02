#ifndef FLATCRAFT_UTIL_H
#define FLATCRAFT_UTIL_H

#include <vector>
#include <string>

#include "src/logger/Logger.h"

namespace Util
{
    template <typename T>
    void printVec(const std::vector<T>& vec)
    {
        std::string str;

        for (int i = 0; i < vec.size(); i++)
        {
            str += std::to_string(vec[i]) + " ";
        }

        Logger::debug(str);
    }

    inline void printVecStr(const std::vector<uint8_t>& vec)
    {
        std::string str;

        for (int i = 0; i < vec.size(); i++)
        {
            str += static_cast<char>(vec[i]);
        }

        Logger::debug(str);
    }
}


#endif