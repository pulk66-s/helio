#include "Graphic/Window/GameWindow.hpp"

namespace graphic
{
    GameWindow::GameWindow()
    {
    }

    void GameWindow::update()
    {
        this->updateStart();
        if (this->displayWin)
            this->displayWin->update();
        this->updateEnd();
    }
}
