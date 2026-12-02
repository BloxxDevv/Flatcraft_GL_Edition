#include "Logger.h"

#include <iostream>
#include <windows.h>

namespace Logger
{
    void init()
    {
        hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    }

    void info(const char* message)
    {
        SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_BLUE);
        std::cout << "[INFO]";
        SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
        std::cout << ": " << message << std::endl;
    }

    void info(const std::string& message)
    {
        SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_BLUE);
        std::cout << "[INFO]";
        SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
        std::cout << ": " << message << std::endl;
    }

    void debug(const char* message)
    {
        SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN);
        std::cout << "[DEBUG]";
        SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
        std::cout << ": " << message << std::endl;
    }

    void debug(const std::string& message)
    {
        SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN);
        std::cout << "[DEBUG]";
        SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
        std::cout << ": " << message << std::endl;
    }

    void warning(const char* message)
    {
        SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN);
        std::cout << "[WARNING]";
        SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
        std::cout << ": " << message << std::endl;
    }

    void warning(const std::string& message)
    {
        SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN);
        std::cout << "[WARNING]";
        SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
        std::cout << ": " << message << std::endl;
    }

    void error(const char* message)
    {
        SetConsoleTextAttribute(hConsole, FOREGROUND_RED);
        std::cout << "[ERROR]";
        SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
        std::cout << ": " << message << std::endl;
    }

    void error(const std::string& message)
    {
        SetConsoleTextAttribute(hConsole, FOREGROUND_RED);
        std::cout << "[ERROR]";
        SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
        std::cout << ": " << message << std::endl;
    }
}