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
        void update();
        void init();
        void destroy();
    };
} // namespace graphic
