#include "Shaders.h"

#include <filesystem>

#include "glad/glad.h"
#include "src/logger/Logger.h"
#include "src/engine/files/FileReader.h"

namespace Shaders
{
    namespace
    {
        void checkShaderStatus(unsigned int shader, const char* name)
        {
            int success;
            char infoLog[512];

            glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

            if (!success)
            {
                glGetShaderInfoLog(shader, 512, nullptr, infoLog);
                Logger::error("Failed to compile shader: " + std::string(name));
                Logger::error(infoLog);
            }
        }

        unsigned int programId;
    }

    void initShaders()
    {
        Logger::info("Initializing Shaders");

        Logger::info("Compiling Vertex Shader");
        unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);

        std::string vertexSource = FileReader::readShaderFile("assets/shaders/main.vert");
        const char * pVertexSource = vertexSource.c_str();

        glShaderSource(vertexShader, 1, &pVertexSource, nullptr);
        glCompileShader(vertexShader);

        checkShaderStatus(vertexShader, "Vertex Shader");

        Logger::info("Compiling Fragment Shader");
        unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

        std::string fragmentSource = FileReader::readShaderFile("assets/shaders/main.frag");
        const char * pFragmentSource = fragmentSource.c_str();

        glShaderSource(fragmentShader, 1, &pFragmentSource, nullptr);
        glCompileShader(fragmentShader);

        checkShaderStatus(fragmentShader, "Fragment Shader");

        Logger::info("Creating Shader Program");

        unsigned int program = glCreateProgram();

        glAttachShader(program, vertexShader);
        glAttachShader(program, fragmentShader);

        glLinkProgram(program);

        glUseProgram(program);

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);

        programId = program;

        Logger::info("Initialized Shaders");
    }

    unsigned int getProgram()
    {
        return programId;
    }
}
