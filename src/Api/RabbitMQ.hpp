#pragma once

#include "Api/IApi.hpp"

#include <boost/asio.hpp>
#include <amqpcpp.h>
#include <amqpcpp/libboostasio.h>
#include <memory>
#include <thread>
#include "Api/Data/Request.hpp"

namespace api
{
    class RabbitMQ : public IApi
    {
    private:
        std::string uuid;
        AMQP::Address address;
        boost::asio::io_context io_context;
        AMQP::LibBoostAsioHandler *handler = nullptr;
        AMQP::TcpConnection *connection = nullptr;
        AMQP::TcpChannel *channel = nullptr;
        std::string callbackQueue = "helio-desktop-testing-dequeue";

        void setupCallbackQueue();
        std::string getExchange(std::string queue);
        std::string getRoutingKey(std::string queue);

    public:
        RabbitMQ(std::string user = "guest", std::string pwd = "guest", std::string host = "localhost", std::string venv = "/");
        int run();
        void call(std::string queue, std::string payload, std::function<void(const char *, std::size_t)> callback);
        void formattedCall(std::string queue, data::Request payload, std::function<void(json, std::size_t)> callback);
    };
} // namespace api
