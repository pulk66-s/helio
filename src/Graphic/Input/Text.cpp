#include "Graphic/Input/Text.hpp"
#include "Graphic/imgui.hpp"
#include <iostream>

namespace graphic::input
{
    Text::Text(std::string label, std::size_t size, std::function<void(std::string)> callback)
    {
        this->label = label;
        this->size = size;
        this->callback = callback;
    }

    void Text::init()
    {
        this->buff = (char *)malloc(sizeof(char) * (this->size + 1));
        memset(this->buff, 0, sizeof(char) * (this->size + 1));
    }

    void Text::update()
    {
        if (ImGui::InputText(this->label.c_str(), this->buff, this->size, ImGuiInputTextFlags_EnterReturnsTrue)) {
            std::cout << "Text::update " << std::string(this->buff) << std::endl;
            this->callback(std::string(this->buff));
        }
    }

    void Text::destroy()
    {
        delete this->buff;
    }

    Text::~Text()
    {
        if (this->buff)
            delete this->buff;
    }
} // namespace graphic::input
