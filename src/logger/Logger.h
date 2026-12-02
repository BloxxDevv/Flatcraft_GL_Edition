#ifndef FLATCRAFT_LOGGER_H
#define FLATCRAFT_LOGGER_H

#include <string>
#include <windows.h>

namespace Logger
{
    static HANDLE hConsole;

    void init();

    void info(const char* message);
    void info(const std::string& message);
    void debug(const char* message);
    void debug(const std::string& message);
    void warning(const char* message);
    void warning(const std::string& message);
    void error(const char* message);
    void error(const std::string& message);
}

#endif
