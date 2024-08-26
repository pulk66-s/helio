#include "Api/Routes/User.hpp"

namespace api::routes
{
    UserRoutes::UserRoutes(std::shared_ptr<AMQP::TcpChannel> channel)
        : RabbitMQ(channel)
    {
    }

    void UserRoutes::getMy(std::string discord_id, AMQP::MessageCallback callback)
    {
        api::data::user::GetMyRequest req(discord_id);

        this->call(this->getMyRoute, req.serialize().dump(), callback);
    }
} // namespace api
