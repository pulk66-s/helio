#pragma once

#include <boost/asio.hpp>
#include <amqpcpp.h>
#include <amqpcpp/libboostasio.h>

#include <string>
#include <functional>
#include <memory>

namespace api
{
    class IApi
    {
        virtual int run() = 0;
        virtual void call(std::string route, std::string payload, AMQP::MessageCallback callback) = 0;
    };
} // namespace api
