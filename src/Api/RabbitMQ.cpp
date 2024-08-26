#include "Api/RabbitMQ.hpp"
#include <random>
#include <sstream>

namespace api
{
    RabbitMQ::RabbitMQ(std::string user, std::string password, std::string host, std::string venv)
    {
        std::stringstream ss;

        ss << std::hex << std::random_device()();
        this->uuid = ss.str();
        this->handler = new AMQP::LibBoostAsioHandler(this->io_context);
        this->connection = new AMQP::TcpConnection(this->handler, this->address);
        this->channel = std::make_shared<AMQP::TcpChannel>(this->connection);
        this->setupCallbackQueue();
    }

    RabbitMQ::RabbitMQ(std::shared_ptr<AMQP::TcpChannel> channel)
    {
        this->channel = channel;
    }

    void RabbitMQ::setupCallbackQueue()
    {
        this->channel->declareQueue(this->callbackQueue, AMQP::exclusive | AMQP::autodelete)
            .onError([](const char *message)
                     { std::cerr << "Can't declare a queue: " << message << std::endl; })
            .onSuccess([&]()
                       { std::cout << "Declared queue with name: " << this->callbackQueue << std::endl; });
    }

    int RabbitMQ::run()
    {
        this->thread = std::thread([&]()
                                   { this->io_context.run(); });
        return 0;
    }

    std::string RabbitMQ::getExchange(std::string queue)
    {
        return queue.substr(0, queue.find("."));
    }

    std::string RabbitMQ::getRoutingKey(std::string queue)
    {
        return queue.substr(queue.find_last_of(".") + 1);
    }

    void RabbitMQ::call(std::string queue, std::string payload, AMQP::MessageCallback onResponse)
    {
        std::cout << this->address << std::endl;

        AMQP::Envelope envelope(payload.c_str(), payload.size());

        std::cout << this->getExchange(queue) << " " << this->getRoutingKey(queue) << " " << this->callbackQueue << " " << payload << std::endl;
        envelope.setCorrelationID(this->uuid);
        envelope.setReplyTo(this->callbackQueue);
        this->channel->consume(this->callbackQueue)
            .onReceived(onResponse)
            .onSuccess([](const std::string &consumerTag)
                       { std::cout << "Successfully set up consumer: " << consumerTag << std::endl; })
            .onError([](const char *message)
                     { std::cerr << "channel consume error: " << message << std::endl; });
        std::cout << "consume" << std::endl;
        this->channel->publish("user", "get_my_user", envelope);
        std::cout << "published" << std::endl;
    }
} // namespace api
