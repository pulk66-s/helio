#pragma once

#include "Api/Data/Request.hpp"

namespace api::data::user
{
    struct GetMyRequest : public Request
    {
        GetMyRequest(std::string discord_id) : Request(discord_id) {}
    };

    struct GetMyResponse : public DeSerializable
    {
        int experience;
        std::size_t gold;
        std::size_t crystal;
        bool is_admin;
        std::string uuid;
        std::string created_at;
        std::string discord_id;
        int level;
        int experience_to_next_level;

        void deserialize(json j)
        {
            std::string gold = j["gold"];
            std::string crystal = j["crystal"];
            std::stringstream goldStream(gold);
            std::stringstream crystalStream(crystal);

            goldStream >> this->gold;
            crystalStream >> this->crystal;
            this->is_admin = j["is_admin"];
            this->uuid = j["uuid"];
            this->created_at = j["created_at"];
            this->discord_id = j["discord_id"];
            this->level = j["level"];
            this->experience_to_next_level = j["experience_to_next_level"];
        }
    };

    struct GetMyInventoryRequest : public Request
    {
        GetMyInventoryRequest(std::string discord_id) : Request(discord_id) {}
    };

    struct GetMyInventoryResponse : public DeSerializable
    {

    };
} // namespace api::data
