#pragma once

#include "Game/Player.hpp"
#include "Api/BackendApi.hpp"
#include "Api/Data/User.hpp"
#include <memory>

namespace game
{
    class Session
    {
    private:
        std::shared_ptr<Player> player = nullptr;

        void setupPlayerOnSuccess(api::data::Response<api::data::user::GetMyResponse> res);

    public:
        api::BackendApi api;

        ~Session();
        void init();
        void setPlayer(std::shared_ptr<Player> player);
        std::shared_ptr<Player> getPlayer();
        void setupPlayer(std::string discordId);
    };
} // namespace game
