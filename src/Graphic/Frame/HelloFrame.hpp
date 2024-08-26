#pragma once

#include "Graphic/imgui.hpp"
#include "Graphic/Frame/IFrame.hpp"
#include "Graphic/Color.hpp"

namespace graphic::frame
{
    class HelloWorldFrame : public IFrame
    {
    private:
        bool open = true;

    public:
        void init();
        void update();
        void destroy();
    };
} // namespace graphic
