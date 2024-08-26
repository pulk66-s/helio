#pragma once

#include "Graphic/Window/SDLWindow.hpp"
#include "Game/Session.hpp"
#include <memory>

namespace graphic::window
{
    class GameWindow : public SDLWindow
    {
    private:
        IWindow *displayWin = nullptr;
        std::shared_ptr<game::Session> session;

    public:
        GameWindow(std::shared_ptr<game::Session> session);
        void update();
        void init(std::string title, int width, int height);
    };
} // namespace Graphic
