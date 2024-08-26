#include "Graphic/Window/GameWindow.hpp"
#include "Graphic/Window/SessionWindow.hpp"
#include "Game/Session.hpp"

namespace graphic::window
{
    GameWindow::GameWindow(std::shared_ptr<game::Session> session)
    {
        this->session = session;
    }

    void GameWindow::init(std::string title, int width, int height)
    {
        this->displayWin = new window::SessionWindow(this->session);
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
