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
            return this->open && ImGui::Begin(this->name.c_str(), &this->open);
        else
            return this->open;
    }

    void AFrame::updateEnd()
    {
        if (this->newWindow)
            ImGui::End();
    }
} // namespace graphic::frame
