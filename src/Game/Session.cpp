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

    void Session::setupPlayerOnSuccess(api::data::user::GetMyResponse res)
    {
        std::cout << "Session::setupPlayerOnSuccess" << std::endl;
    }

    void Session::setupPlayer(std::string discordId)
    {
        std::cout << "setupPlayer " << discordId << std::endl;
        // this->api.user->getMy(discordId, [this](api::data::user::GetMyResponse res)
        //                      { this->setupPlayerOnSuccess(res); });
        this->api.user->getMy(discordId);
    }
} // namespace game
