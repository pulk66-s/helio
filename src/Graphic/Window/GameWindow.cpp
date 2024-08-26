#include "Graphic/Window/GameWindow.hpp"
#include "Graphic/Window/SessionWindow.hpp"

namespace graphic::window
{
    GameWindow::GameWindow()
    {
    }

    void GameWindow::init(std::string title, int width, int height)
    {
        this->displayWin = new window::SessionWindow();
        this->displayWin->init(title, width, height);
    }

    void GameWindow::update()
    {
        if (this->displayWin)
        {
            this->displayWin->update();
            return;
        }
        this->updateStart();
        this->updateEnd();
    }
}
