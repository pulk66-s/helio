#pragma once

#include "Graphic/Frame/AFrame.hpp"
#include "Graphic/Input/Text.hpp"
#include "Graphic/Text.hpp"

namespace graphic::frame
{
    class LoginFrame : public AFrame
    {
    private:
        input::Text inputText;
        Text inputLabel;

        void inputResult(std::string name);

    public:
        LoginFrame();
        void init();
        void update();
        void destroy();
    };
} // namespace graphic
