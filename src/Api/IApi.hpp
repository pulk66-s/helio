#pragma once

#include <string>

namespace api
{
    class IApi
    {
        virtual int run() = 0;
        virtual void call(std::string route, std::string payload) = 0;
    };
} // namespace api
