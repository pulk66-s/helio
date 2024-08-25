#pragma once

#include <string>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace api::data
{
    class Serializable
    {
    public:
        virtual json serialize() = 0;
    };

    class DeSerializable
    {
    public:
        virtual void deserialize(json data) = 0;
    };

    class Response : public DeSerializable
    {
    };

    class Request : public Serializable
    {
    public:
        std::string discord_id;
        std::shared_ptr<Serializable> payload = nullptr;

        Request(std::string discord_id);
        json serialize(void);
    };
} // namespace api
