#pragma once

#include "Graphic/Frame/AFrame.hpp"

namespace graphic::frame
{
    class LoginFrame : public AFrame
    {
    private:
        bool open = false;

    public:
        LoginFrame();
        void init();
        void update();
        void destroy();
    };
} // namespace graphic
