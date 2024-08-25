#include "Api/Routes/User.hpp"

namespace api::routes
{
    void UserRoutes::getMy(std::string discord_id, std::function<void(data::user::GetMyResponse)> callback)
    {
        data::Request req(discord_id);

        std::cout << "UserRoutes::getMy" << std::endl;
        this->formattedCall(this->getMyRoute, req, [callback](json res, std::size_t size)
                            { 
                                std::cout << "DONE " << std::endl;
                                data::user::GetMyResponse data;

                                data.deserialize(res);
                                callback(data); });
    }
} // namespace api
