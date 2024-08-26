#include "Graphic/Frame/LoginFrame.hpp"
#include <iostream>

namespace graphic::frame
{
    LoginFrame::LoginFrame()
        : AFrame("Login"), inputText("Login input", 25, [this](std::string value)
                                     { this->inputResult(value); }),
          inputLabel("Discord Id", true)
    {
    }

    void LoginFrame::inputResult(std::string value)
    {
        std::cout << "value: " << value << std::endl;
    }

    void LoginFrame::destroy()
    {
        this->inputLabel.destroy();
        this->inputText.destroy();
    }

    void LoginFrame::init()
    {
        this->inputLabel.init();
        this->inputText.init();
    }

    void LoginFrame::update()
    {
        if (!this->updateStart())
            return;
        this->inputText.update();
        this->updateEnd();
    }
} // namespace graphic::frame
