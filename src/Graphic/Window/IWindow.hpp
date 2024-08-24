#pragma once

#include <string>

namespace graphic
{
    class IWindow
    {
    public:
        virtual void update(void) = 0;
        virtual void checkEvents(void) = 0;
        virtual void init(std::string title, int width, int height) = 0;
        virtual void destroy(void) = 0;
        virtual bool exit(void) = 0;
    };
}
