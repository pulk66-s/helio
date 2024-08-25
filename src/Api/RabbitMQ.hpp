#pragma once

#include "Api/IApi.hpp"

#include <boost/asio.hpp>
#include <amqpcpp.h>
#include <amqpcpp/libboostasio.h>
#include <memory>
#include <thread>

namespace api
{
    class RabbitMQ : public IApi
    {
    private:
        std::string uuid;
        AMQP::Address address;
        boost::asio::io_context io_context;
        std::shared_ptr<AMQP::LibBoostAsioHandler> handler = nullptr;
        std::shared_ptr<AMQP::TcpConnection> connection = nullptr;
        std::shared_ptr<AMQP::TcpChannel> channel = nullptr;
        std::string callbackQueue;
        std::thread io_thread;

        void setupCallbackQueue();
        std::shared_ptr<AMQP::Envelope> createEnvelope(std::string payload);
        std::string getExchange(std::string queue);
        std::string getRoutingKey(std::string queue);

    public:
        RabbitMQ(std::string user = "guest", std::string pwd = "guest", std::string host = "localhost", std::string venv = "/");
        ~RabbitMQ();
        int run();
        void call(std::string queue, std::string payload);
    };
} // namespace api
