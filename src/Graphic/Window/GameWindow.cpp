#include "Graphic/Window/GameWindow.hpp"

namespace graphic
{
    GameWindow::GameWindow()
    {
    }

    void GameWindow::update()
    {
        this->updateStart();
        this->updateEnd();
    }
}
