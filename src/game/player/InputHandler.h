#ifndef FLATCRAFT_INPUTHANDLER_H
#define FLATCRAFT_INPUTHANDLER_H
#include <functional>


class InputHandler
{

public:
    bool keys[10];
    bool toggled[10];

    void setKey(int key, bool value, bool repeat = true, const std::function<void()>& callback = nullptr);
};


#endif
