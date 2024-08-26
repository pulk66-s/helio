#include "Graphic/Window/SessionWindow.hpp"

namespace graphic::window
{
    void SessionWindow::init(std::string title, int width, int height)
    {
        SDLWindow::init(title, width, height);
        this->login.init();
    }

    void SessionWindow::update()
    {
        this->updateStart();
        if (!this->player)
            this->login.update();
        this->updateEnd();
    }
} // namespace graphic::window
