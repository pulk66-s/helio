#pragma once

#include "Api/IApi.hpp"

#include <memory>
#include <thread>
#include "Api/Data/Request.hpp"

namespace api
{
    class RabbitMQ : public IApi
    {
    protected:
        std::string uuid;
        std::shared_ptr<AMQP::TcpChannel> channel = nullptr;

    private:
        AMQP::Address address = AMQP::Address("amqp://helio:heliopwd@localhost/");
        boost::asio::io_context io_context;
        AMQP::LibBoostAsioHandler *handler = nullptr;
        AMQP::TcpConnection *connection = nullptr;
        std::string callbackQueue = "helio-desktop-testing-dequeue";
        std::thread thread;

        void setupCallbackQueue();
        std::string getExchange(std::string queue);
        std::string getRoutingKey(std::string queue);

    public:
        RabbitMQ(std::string user = "guest", std::string pwd = "guest", std::string host = "localhost", std::string venv = "/");
        RabbitMQ(std::shared_ptr<AMQP::TcpChannel> channel);
        void run();
        void stop();
        void call(std::string queue, std::string payload, AMQP::MessageCallback callback);
    };
} // namespace api
