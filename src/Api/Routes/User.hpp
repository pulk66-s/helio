#pragma once

#include <string>
#include "Api/BackendApi.hpp"
#include "Api/Data/User.hpp"

namespace api::routes
{
    class UserRoutes : public BackendApi
    {
    private:
        std::string getMyRoute = "user.rpc.get_my_user";

    public:
        void getMy(std::string discord_id, std::function<void(data::user::GetMyResponse)> res);
    };
} // namespace api
