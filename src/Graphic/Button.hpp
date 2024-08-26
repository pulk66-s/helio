#pragma once

#include "Graphic/Frame/IFrame.hpp"
#include <string>
#include <functional>

namespace graphic
{
    class Button : public IFrame
    {
    private:
        std::string name;
        std::function<void()> callback;

    public:
        Button(std::string name);
        void init(std::function<void()> callback);
        void init();
        void destroy();
        void update();
    };
} // namespace graphic
