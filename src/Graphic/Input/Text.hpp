#pragma once

#include "Graphic/Frame/IFrame.hpp"
#include <cstdint>
#include <string>
#include <functional>

namespace graphic::input
{
    class Text : public IFrame
    {
    private:
        std::string label;
        char *buff;
        std::size_t size;
        std::function<void(std::string)> callback;

    public:
        Text(std::string label, std::size_t size, std::function<void(std::string)> callback);
        ~Text();
        void update();
        void destroy();
        void init();
    };
} // namespace graphic::input
