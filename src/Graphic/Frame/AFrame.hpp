#pragma once

#include "Graphic/Frame/IFrame.hpp"
#include <string>

namespace graphic::frame
{
    class AFrame : public IFrame
    {
    protected:
        bool open = false;
        std::string name;

    public:
        AFrame(std::string name = "noName");
        void init();
        void updateEnd();
        bool updateStart();
        void destroy();
    };
} // namespace graphic
