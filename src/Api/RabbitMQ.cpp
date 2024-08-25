#include "Api/RabbitMQ.hpp"
#include <random>
#include <sstream>

namespace api
{
    RabbitMQ::RabbitMQ(std::string user, std::string password, std::string host, std::string venv)
        : address(AMQP::Address("amqp://" + user + ":" + password + "@" + host + venv))
    {
        std::stringstream ss;

        ss << std::hex << std::random_device()();
        this->uuid = ss.str();
        this->handler = new AMQP::LibBoostAsioHandler(this->io_context);
        this->connection = new AMQP::TcpConnection(this->handler, this->address);
        this->channel = new AMQP::TcpChannel(this->connection);
        this->setupCallbackQueue();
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
        return this->io_context.run();
    }

    std::string RabbitMQ::getExchange(std::string queue)
    {
        return queue.substr(0, queue.find("."));
    }

    std::string RabbitMQ::getRoutingKey(std::string queue)
    {
        return queue.substr(queue.find_last_of(".") + 1);
    }

    void RabbitMQ::call(std::string queue, std::string payload, std::function<void(const char *, std::size_t)> callback)
    {
        std::cout << this->address << std::endl;
        // std::string message = "{ \"discord_id\": \"testingUser123\", \"payload\": {} }";

        AMQP::Envelope envelope(payload.c_str(), payload.size());
        AMQP::MessageCallback onResponse = [&](const AMQP::Message &message, uint64_t deliveryTag, bool redelivered)
        {
            std::cout << "received" << std::endl;
            if (message.correlationID() == this->uuid)
            {
                char *buff = (char *)malloc(sizeof(char) * (message.bodySize() + 1));

                memset(buff, 0, sizeof(char) * (message.bodySize() + 1));
                memcpy(buff, message.body(), sizeof(char) * (message.bodySize()));
                std::cout << "Received response: " << buff << std::endl;
                callback(buff, message.bodySize());
                free(buff);
            }
        };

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

    void RabbitMQ::formattedCall(std::string queue, data::Request payload, std::function<void(json, std::size_t)> callback)
    {
        json j = payload.serialize();

        std::cout << "dump " << j.dump() << std::endl;
        this->call(queue, j.dump(), [&](const char *data, std::size_t size)
                   {
            std::cout << "RabbitMQ::formattedCall" << std::endl;
            callback(json::parse(data), size); });
    }
} // namespace api
