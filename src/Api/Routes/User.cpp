#include "Api/Routes/User.hpp"

namespace api::routes
{
    UserRoutes::UserRoutes(std::shared_ptr<AMQP::TcpChannel> channel)
        : RabbitMQ(channel)
    {
    }

    void UserRoutes::getMy(std::string discord_id)
    {
        api::data::user::GetMyRequest req(discord_id);
        AMQP::MessageCallback fn = [&](const AMQP::Message &message, uint64_t deliveryTag, bool redelivered)
        {
            if (message.correlationID() != this->uuid)
                return;

            char *buff = (char *)malloc(sizeof(char) * (message.bodySize() + 1));

            memset(buff, 0, sizeof(char) * (message.bodySize() + 1));
            memcpy(buff, message.body(), sizeof(char) * (message.bodySize()));
            std::cout << "Received response: " << buff << std::endl;
        };
        std::cout << "DONE" << std::endl;

        std::cout << "UserRoutes::getMy" << std::endl;
        this->call(this->getMyRoute, req.serialize().dump(), fn);
    }
} // namespace api
