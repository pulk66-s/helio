#pragma once

#include "Graphic/Window/AWindow.hpp"

namespace graphic
{
    class GameWindow : public AWindow
    {
    public:
        GameWindow();
        void update();
    };
} // namespace Graphic
