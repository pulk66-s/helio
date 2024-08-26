#include "Graphic/Frame/LoginFrame.hpp"
#include <iostream>

namespace graphic::frame
{
    LoginFrame::LoginFrame() : AFrame("Login") {}

    void LoginFrame::destroy()
    {
    }

    void LoginFrame::init()
    {
    }

    void LoginFrame::update()
    {
        if (!this->updateStart())
            return;
        this->updateEnd();
        std::cout << "LoginFrame::update" << std::endl;
    }
} // namespace graphic::frame
