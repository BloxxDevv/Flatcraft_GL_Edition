#include "Textures.h"

#include <filesystem>
#include <map>
#include <glad/glad.h>

#include "src/engine/files/FileReader.h"
#include "src/logger/Logger.h"

namespace Textures
{
    std::map<const char*, int> idMap = std::map<const char*, int>();

    int loadTexture(const char* path)
    {
        if (idMap.contains(path))
            return idMap.at(path);

        int width, height;

        std::vector<uint8_t> data = FileReader::readPNG(path, &width, &height);

        unsigned int texture;
        glGenTextures(1, &texture);
        glBindTexture(GL_TEXTURE_2D, texture);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data.data());
        glGenerateMipmap(GL_TEXTURE_2D);

        glBindTexture(GL_TEXTURE_2D, 0);

        idMap.insert(std::pair<const char*, int>(path, texture));
        return texture;
    }
}
