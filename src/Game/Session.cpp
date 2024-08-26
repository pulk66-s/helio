#include "Game/Session.hpp"

namespace game
{
    void Session::setPlayer(std::shared_ptr<Player> player)
    {
        this->player = player;
    }

    Session::~Session()
    {
        std::cout << "Session::~Session" << std::endl;
    }

    std::shared_ptr<Player> Session::getPlayer()
    {
        return this->player;
    }

    void Session::init()
    {
    }

    void Session::setupPlayerOnSuccess(api::data::Response<api::data::user::GetMyResponse> res)
    {
        this->player = std::make_shared<Player>(res.data.data);
    }

    void Session::setupPlayer(std::string discordId)
    {
        std::cout << "setupPlayer " << discordId << std::endl;

        this->api.user->getMy(discordId, [&](const AMQP::Message &message, uint64_t deliveryTag, bool redelivered)
                              {
            api::data::Response<api::data::user::GetMyResponse> res;

            char *buff = (char *)malloc(sizeof(char) * (message.bodySize() + 1));

            memset(buff, 0, sizeof(char) * (message.bodySize() + 1));
            memcpy(buff, message.body(), sizeof(char) * (message.bodySize()));
            std::cout << "Received response: " << buff << std::endl;
            res.deserialize(json::parse(buff));
            this->setupPlayerOnSuccess(res);
            free(buff); });
    }
} // namespace game
