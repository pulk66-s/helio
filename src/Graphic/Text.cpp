#include "Graphic/Text.hpp"
#include "Graphic/imgui.hpp"

namespace graphic
{
    Text::Text(std::string value, bool newline)
    {
        this->value = value;
        this->newline = newline;
    }

    void Text::init()
    {
    }

    void Text::update()
    {
        ImGui::Text(this->value.c_str());
        if (this->newline)
            ImGui::NewLine();
    }

    void Text::destroy()
    {
    }
} // namespace graphic
