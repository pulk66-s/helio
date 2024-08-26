#include "Graphic/Text.hpp"
#include "Graphic/imgui.hpp"
#include <iostream>

namespace graphic
{
    Text::Text(std::string value, bool newline)
    {
        this->value = value;
        this->newline = newline;
    }

    Text::Text(bool value, bool newline)
    {
        this->value = value ? "true" : "false";
        this->newline = newline;
    }

    Text::Text(std::size_t value, bool newline)
    {
        this->value = std::to_string(value);
        this->newline = newline;
    }

    Text::Text(int value, bool newline)
    {
        this->value = std::to_string(value);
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
