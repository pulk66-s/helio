#pragma once

#include <string>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace api::data
{
    struct Serializable
    {
        virtual json serialize() = 0;
    };

    struct DeSerializable
    {
        virtual void deserialize(json data) = 0;
    };

    template <typename T>
    struct ResponseStatus : public DeSerializable
    {
        int status;
        T data;

        void deserialize(json j)
        {
            this->status = j["status"];
            this->data.deserialize(j["data"]);
        }
    };

    template <typename T>
    struct Response : public DeSerializable
    {
        std::string event;
        ResponseStatus<T> data;

        void deserialize(json j)
        {
            this->event = j["event"];
            this->data.deserialize(j["data"]);
        }
    };

    struct Request : public Serializable
    {
        std::string discord_id;
        std::shared_ptr<Serializable> payload = nullptr;

        Request(std::string discord_id);
        json serialize(void);
    };
} // namespace api
