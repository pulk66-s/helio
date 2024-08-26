#include "Api/BackendApi.hpp"

namespace api
{
    BackendApi::BackendApi() : RabbitMQ("helio", "heliopwd")
    {
        this->user = std::make_shared<routes::UserRoutes>(this->channel);
    }
}
