#pragma once

#include <string>
#include "Api/RabbitMQ.hpp"
#include "Api/Data/User.hpp"

namespace api::routes
{
    class UserRoutes : public RabbitMQ
    {
    private:
        std::string getMyRoute = "user.rpc.get_my_user";
        std::string getMyInventoryRoute = "user.rpc.get_my_inventory";

    public:
        UserRoutes(std::shared_ptr<AMQP::TcpChannel> channel);
        void getMy(std::string discord_id, AMQP::MessageCallback callback);
        void getMyInventory(std::string discord_id, AMQP::MessageCallback callback);
    };
} // namespace api
