#pragma once

#include <string>
#include <functional>

namespace api
{
    class IApi
    {
        virtual int run() = 0;
        virtual void call(std::string route, std::string payload, std::function<void(const char *, std::size_t)> callback) = 0;
    };
} // namespace api
