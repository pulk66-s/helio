#include "Graphic/Window/SessionWindow.hpp"

namespace graphic::window
{
    SessionWindow::SessionWindow(std::shared_ptr<game::Session> session)
        : login(session), playerFrame(session)
    {
        this->session = session;
    }

    void SessionWindow::init(std::string title, int width, int height)
    {
        SDLWindow::init(title, width, height);
        this->login.init();
        this->playerFrame.init();
    }

    void SessionWindow::destroy()
    {
        SDLWindow::destroy();
        this->login.destroy();
        this->playerFrame.destroy();
    }

    void SessionWindow::update()
    {
        this->updateStart();
        if (this->session->getPlayer())
        {
            this->playerFrame.update();
        }
        else
        {
            this->login.update();
        }
        this->updateEnd();
    }
} // namespace graphic::window
