#pragma once

#include "Graphic/Window/AWindow.hpp"
#include "Graphic/Frame/HelloFrame.hpp"

namespace graphic
{
    class HelloWindow : public AWindow
    {
    private:
        HelloWorldFrame frame;

    public:
        HelloWindow();
        void update();
    };
} // namespace graphic
