#include "Graphic/Frame/AFrame.hpp"
#include "Graphic/imgui.hpp"

namespace graphic::frame
{
    AFrame::AFrame(std::string name, bool newWindow)
    {
        this->name = name;
        this->newWindow = newWindow;
    }

    void AFrame::destroy()
    {
    }

    void AFrame::init()
    {
    }

    bool AFrame::updateStart()
    {
        if (this->newWindow)
            return this->_open && ImGui::Begin(this->name.c_str(), &this->_open);
        else
            return this->_open;
    }

    void AFrame::updateEnd()
    {
        if (this->newWindow)
            ImGui::End();
    }

    void AFrame::close()
    {
        this->_open = false;
    }

    void AFrame::open()
    {
        this->_open = true;
    }
} // namespace graphic::frame
