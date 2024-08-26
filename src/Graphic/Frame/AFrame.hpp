#pragma once

#include "Graphic/Frame/IFrame.hpp"
#include <string>

namespace graphic::frame
{
    class AFrame : public IFrame
    {
    protected:
        bool _open = true;
        std::string name;
        bool newWindow;

    public:
        AFrame(std::string name = "noName", bool newWindow = false);
        void init();
        void updateEnd();
        bool updateStart();
        void destroy();
        void close();
        void open();
    };
} // namespace graphic
