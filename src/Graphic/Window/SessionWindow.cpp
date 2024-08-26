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
    }

    void SessionWindow::update()
    {
        this->updateStart();
        if (this->session->getPlayer())
        {
            // std::cout << "playerFrame" << std::endl;
            this->playerFrame.update();
        }
        else
        {
            // std::cout << "login" << std::endl;
            this->login.update();
        }
        this->updateEnd();
    }
} // namespace graphic::window
