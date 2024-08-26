#pragma once

#include "Graphic/Frame/IFrame.hpp"
#include <string>

namespace graphic
{
    class Text : public IFrame
    {
    private:
        std::string value;
        bool newline;

    public:
        Text(std::string value, bool newline = false);
        Text(std::size_t value, bool newline = false);
        Text(bool value, bool newline = false);
        Text(int value, bool newline = false);

        void update();
        void init();
        void destroy();

        void setValue(std::string value) { this->value = value; };
        void setValue(bool value) { this->value = value ? "true" : "false"; };
        void setValue(int value) { this->value = std::to_string(value); };
        void setValue(std::size_t value) { this->value = std::to_string(value); };

        std::string getValue() { return this->value; };
    };
} // namespace graphic
