#pragma once

#include "Api/Data/Request.hpp"

namespace api::data::user
{
    class GetMyRequest : public Request
    {
    public:
        GetMyRequest(std::string discord_id) : Request(discord_id) {}
    };

    class GetMyResponse : public Response
    {
    public:
        void deserialize(json data)
        {
            std::cout << "GetMyResponse deserialize" << std::endl;
        }
    };
} // namespace api::data
