#include "Graphic/Button.hpp"
#include "Graphic/imgui.hpp"
#include <iostream>

namespace graphic
{
    Button::Button(std::string name)
    {
        this->name = name;
    }

    void Button::init()
    {
        this->callback = []() {};
    }

    void Button::init(std::function<void()> callback)
    {
        this->callback = callback;
    }

    void Button::update()
    {
        if (ImGui::Button(this->name.c_str()))
        {
            if (this->callback)
                this->callback();
        }
    }

    void Button::destroy()
    {
    }
} // namespace graphic
