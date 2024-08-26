#pragma once

#include "Graphic/Window/AWindow.hpp"
#include "Graphic/Frame/HelloFrame.hpp"

namespace graphic::window
{
    class HelloWindow : public AWindow
    {
    private:
        frame::HelloWorldFrame frame;

    public:
        HelloWindow();
        void update();
    };
} // namespace graphic
