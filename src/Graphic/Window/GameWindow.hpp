#pragma once

#include "Graphic/Window/SDLWindow.hpp"
#include <memory>

namespace graphic::window
{
    class GameWindow : public SDLWindow
    {
    private:
        IWindow *displayWin = nullptr;

    public:
        GameWindow();
        void update();
        void init(std::string title, int width, int height);
    };
} // namespace Graphic
