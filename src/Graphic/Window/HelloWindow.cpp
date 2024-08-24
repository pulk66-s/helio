#include "Graphic/Window/HelloWindow.hpp"

namespace graphic
{
    HelloWindow::HelloWindow()
    {
    }

    void HelloWindow::update()
    {
        this->updateStart();
        this->frame.update();
        this->updateEnd();
    }
} // namespace graphic
