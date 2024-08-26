#include "Graphic/Frame/AFrame.hpp"
#include "Graphic/imgui.hpp"

namespace graphic::frame
{
    AFrame::AFrame(std::string name) : name(name)
    {
    }

    void AFrame::destroy()
    {
    }

    void AFrame::init()
    {
    }

    bool AFrame::updateStart()
    {
        return this->open && ImGui::Begin(this->name.c_str(), &this->open);
    }

    void AFrame::updateEnd()
    {
        ImGui::End();
    }
} // namespace graphic::frame
