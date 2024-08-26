#pragma once

#include "Graphic/Window/SDLWindow.hpp"
#include "Graphic/Frame/LoginFrame.hpp"
#include "Graphic/Frame/PlayerFrame.hpp"
#include "Game/Player.hpp"
#include "Game/Session.hpp"
#include <memory>

namespace graphic::window
{
    class SessionWindow : public SDLWindow
    {
    private:
        frame::LoginFrame login;
        frame::PlayerFrame playerFrame;
        std::shared_ptr<game::Session> session;

    public:
        SessionWindow(std::shared_ptr<game::Session> session);
        void update();
        void destroy();
        void init(std::string title, int width, int height);
    };
} // namespace graphic
