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
        this->handler = std::make_unique<AMQP::LibBoostAsioHandler>(this->io_context);
        this->connection = std::make_unique<AMQP::TcpConnection>(&*this->handler, this->address);
        this->channel = std::make_unique<AMQP::TcpChannel>(&*this->connection);
        this->setupCallbackQueue();
    }

    RabbitMQ::~RabbitMQ()
    {
        this->io_thread.join();
    }

    void RabbitMQ::setupCallbackQueue()
    {
        this->channel->declareQueue("helio-desktop-queue", AMQP::exclusive | AMQP::autodelete)
            .onError([](const char *message)
                     { std::cerr << "Can't declare a queue: " << message << std::endl; })
            .onSuccess([this]()
                       {
                        this->callbackQueue = "helio-desktop-queue";
                        std::cout << "Declared queue with name: helio-desktop-queue" << std::endl; });
    }

    int RabbitMQ::run()
    {
        this->io_thread = std::thread([this]()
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

    std::shared_ptr<AMQP::Envelope> RabbitMQ::createEnvelope(std::string payload)
    {
        std::shared_ptr<AMQP::Envelope> enveloppe = std::make_unique<AMQP::Envelope>(payload.c_str(), payload.size());

        enveloppe->setCorrelationID(this->uuid);
        enveloppe->setReplyTo(this->callbackQueue);
        return enveloppe;
    }

    void RabbitMQ::call(std::string queue, std::string payload)
    {
        AMQP::MessageCallback onResponse = [this](const AMQP::Message &message, uint64_t deliveryTag, bool redelivered)
        {
            std::cout << "received" << std::endl;
            if (message.correlationID() == this->uuid)
            {
                char *buff = (char *)malloc(sizeof(char) * (message.bodySize() + 1));

                memset(buff, 0, sizeof(char) * (message.bodySize() + 1));
                memcpy(buff, message.body(), sizeof(char) * (message.bodySize()));
                std::cout << "Received response: " << buff << std::endl;
                free(buff);
            }
        };

        std::cout << this->getExchange(queue) << " " << this->getRoutingKey(queue) << std::endl;
        this->channel->consume(this->callbackQueue)
            .onReceived(onResponse)
            .onSuccess([](const std::string &consumerTag)
                       { std::cout << "Successfully set up consumer: " << consumerTag << std::endl; });
        this->channel->publish(this->getExchange(queue), this->getRoutingKey(queue), *this->createEnvelope(payload));
    }
} // namespace api
