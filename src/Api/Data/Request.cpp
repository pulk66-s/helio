#include "Api/Data/Request.hpp"

namespace api::data
{
    Request::Request(std::string discord_id) : discord_id(discord_id)
    {
    }

    json Request::serialize(void)
    {
        json j;

        j["discord_id"] = this->discord_id;
        if (!this->payload)
            j["payload"] = json({});
        else
            j["payload"] = this->payload->serialize();
        return j;
    };
} // namespace api::data
