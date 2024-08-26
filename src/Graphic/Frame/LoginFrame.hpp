#pragma once

#include "Graphic/Frame/AFrame.hpp"
#include "Graphic/Input/Text.hpp"
#include "Game/Session.hpp"
#include "Graphic/Text.hpp"
#include <memory>

namespace graphic::frame
{
    class LoginFrame : public AFrame
    {
    private:
        input::Text inputText;
        Text inputLabel;
        std::shared_ptr<game::Session> session;

        void inputResult(std::string name);

    public:
        LoginFrame(std::shared_ptr<game::Session> session);
        ~LoginFrame();
        void init();
        void update();
        void destroy();
    };
} // namespace graphic
