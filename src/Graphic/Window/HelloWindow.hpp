#pragma once

#include "Graphic/Window/SDLWindow.hpp"
#include "Graphic/Frame/HelloFrame.hpp"

namespace graphic
{
    class HelloWindow : public SDLWindow
    {
    private:
        HelloWorldFrame frame;

    public:
        HelloWindow();
        void update();
    };
} // namespace graphic
