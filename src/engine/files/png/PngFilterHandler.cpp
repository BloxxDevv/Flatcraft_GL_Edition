#include "PngFilterHandler.h"

#include <stdexcept>

#include "src/util/Util.h"

namespace PngFilterHandler
{
    static uint8_t noFilter(const uint8_t x)
    {
        return x;
    }

    static uint8_t subFilter(const uint8_t x, const uint8_t a)
    {
        return x + a;
    }

    static uint8_t upFilter(const uint8_t x, const uint8_t b)
    {
        return x + b;
    }

    static uint8_t averageFilter(const uint8_t x, const uint8_t a, const uint8_t b)
    {
        return x + (a + b) / 2;
    }

    static uint8_t paethFilter(const uint8_t x, const uint8_t a, const uint8_t b, const uint8_t c)
    {
        const int guess = a + b - c;

        int da = guess - a;
        if (da < 0) da *= -1;

        int db = guess - b;
        if (db < 0) db *= -1;

        int dc = guess - c;
        if (dc < 0) dc *= -1;

        if (da <= db && da <= dc) return x+a;
        if (db <= dc) return x+b;
        return x+c;
    }

    static void unfilterRow(std::vector<uint8_t>& data, std::vector<uint8_t>& output, size_t stride, uint8_t bytesPerPixel, uint8_t filterMode, size_t row)
    {
        if (filterMode == 0)
        {
            for (int i = 0; i < stride; i++)
            {
                const uint8_t x = data[row * (stride+1) + i + 1];

                output.push_back(noFilter(x));
            }
        }else if (filterMode == 1)
        {
            for (int i = 0; i < stride; i++)
            {
                const uint8_t x = data[row * (stride+1) + i + 1];
                const uint8_t a = (i < bytesPerPixel) ? 0 : output[row * stride + i - bytesPerPixel];

                output.push_back(subFilter(x, a));
            }
        }else if (filterMode == 2)
        {
            for (int i = 0; i < stride; i++)
            {
                const uint8_t x = data[row * (stride+1) + i + 1];
                const uint8_t b = (row == 0) ? 0 : output[(row - 1) * stride + i];

                output.push_back(upFilter(x, b));
            }
        }else if (filterMode == 3)
        {
            for (int i = 0; i < stride; i++)
            {
                const uint8_t x = data[row * (stride+1) + i + 1];
                const uint8_t a = (i < bytesPerPixel) ? 0 : output[row * stride + i - bytesPerPixel];
                const uint8_t b = (row == 0) ? 0 : output[(row - 1) * stride + i];

                output.push_back(averageFilter(x, a, b));
            }
        }else if (filterMode == 4)
        {
            for (int i = 0; i < stride; i++)
            {
                const uint8_t x = data[row * (stride+1) + i + 1];
                const uint8_t a = (i < bytesPerPixel) ? 0 : output[row * stride + i - bytesPerPixel];
                const uint8_t b = (row == 0) ? 0 : output[(row - 1) * stride + i];
                const uint8_t c = (i < bytesPerPixel || row == 0) ? 0 : output[(row - 1) * stride + i - bytesPerPixel];

                output.push_back(paethFilter(x, a, b, c));
            }
        }
    }

    std::vector<uint8_t> unfilter(std::vector<uint8_t>& data, const size_t stride, const uint8_t bytesPerPixel)
    {
        const size_t rows = data.size() / (stride + 1);

        std::vector<uint8_t> output;

        for (size_t row = 0; row < rows; row++)
        {
            const uint8_t filterMode = data[row * (stride + 1)];
            unfilterRow(data, output, stride, bytesPerPixel, filterMode, row);
        }

        return output;
    }
}
