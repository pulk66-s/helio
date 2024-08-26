#pragma once

#include "Graphic/Window/SDLWindow.hpp"
#include "Graphic/Frame/LoginFrame.hpp"
#include "Game/Player.hpp"
#include <memory>

namespace graphic::window
{
    class SessionWindow : public SDLWindow
    {
    private:
        frame::LoginFrame login;
        std::shared_ptr<game::Player> player = nullptr;

    public:
        void update();
        void init(std::string title, int width, int height);
    };
} // namespace graphic
