#pragma once

#include "Graphic/Window/AWindow.hpp"
#include <memory>

namespace graphic
{
    class GameWindow : public AWindow
    {
    private:
        std::unique_ptr<IWindow> displayWin = nullptr;

    public:
        GameWindow();
        void update();
    };
} // namespace Graphic
