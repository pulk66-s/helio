#include <unistd.h>
#include <amqpcpp.h>
#include <amqpcpp/libboostasio.h>
#include <boost/asio.hpp>
#include <iostream>
#include <random>
#include <string>
#include <stdlib.h>
#include <thread>

std::string generateUuid()
{
    std::stringstream ss;
    ss << std::hex << std::random_device()();
    return ss.str();
}

int main()
{
    // Create a Boost ASIO io_context
    boost::asio::io_context io_context;

    // Create an AMQP handler using Boost ASIO
    AMQP::LibBoostAsioHandler handler(io_context);

    // Create a connection and channel to RabbitMQ
    AMQP::TcpConnection connection(&handler, AMQP::Address("amqp://helio:heliopwd@localhost/"));
    AMQP::TcpChannel channel(&connection);
    std::string name = "testingqueue";

    channel.declareQueue(name, AMQP::exclusive | AMQP::autodelete)
        .onSuccess([]()
                   { std::cout << "done" << std::endl; });

    // Declare the callback queue (usually named with a UUID)
    std::string callbackQueue = name;

    // Declare the request message and correlation ID
    std::string message = "{\"discord_id\":\"Hello\",\"payload\":{}}";
    std::string correlationId = generateUuid();

    // Declare the RPC callback function
    auto onResponse = [&](const AMQP::Message &message, uint64_t deliveryTag, bool redelivered)
    {
        if (message.correlationID() == correlationId)
        {
            char *buff = (char *)malloc(sizeof(char) * (message.bodySize() + 1));

            memset(buff, 0, sizeof(char) * (message.bodySize() + 1));
            memcpy(buff, message.body(), sizeof(char) * (message.bodySize()));
            std::cout << "Received response: " << buff << std::endl;
            free(buff);
        }
    };

    // Setup the consumer for the callback queue
    channel.consume(callbackQueue)
        .onReceived(onResponse)
        .onSuccess([](const std::string &consumerTag)
                   { std::cout << "Successfully set up consumer: " << consumerTag << std::endl; });

    // Publish the RPC request to the server's queue
    AMQP::Envelope env(message.c_str(), message.size());
    env.setCorrelationID(correlationId);
    env.setReplyTo(callbackQueue);

    channel.publish("user", "get_my_user", env);
    std::cout << "Sent request: " << message << std::endl;

    // Run the Boost ASIO event loop
    std::thread t([&]()
                  { io_context.run(); });

    usleep(3 * 1000000);
    io_context.stop();
    t.join();
    return 0;
}
