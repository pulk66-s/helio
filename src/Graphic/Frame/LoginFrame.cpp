#include "Graphic/Frame/LoginFrame.hpp"
#include <iostream>

namespace graphic::frame
{
    LoginFrame::LoginFrame(std::shared_ptr<game::Session> session)
        : AFrame("Login"), inputText("Login input", 25, [this](std::string value)
                                     { this->inputResult(value); }),
          inputLabel("Discord Id", true)
    {
        this->session = session;
    }

    LoginFrame::~LoginFrame()
    {
        std::cout << "LoginFrame::~LoginFrame" << std::endl;
    }

    void LoginFrame::inputResult(std::string value)
    {
        this->session->setupPlayer(value);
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
