#include "InputHandler.h"

#include <functional>

void InputHandler::setKey(int key, bool value, bool repeat, const std::function<void()>& callback)
{
    if (repeat)
    {
        keys[key] = value;
        return;
    }

    if (!toggled[key] && value)
    {
        callback();
    }

    toggled[key] = value;
}
