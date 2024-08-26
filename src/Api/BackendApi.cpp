#include "Api/BackendApi.hpp"

namespace api
{
    BackendApi::BackendApi() : RabbitMQ("helio", "heliopwd")
    {
        std::cout << "second" << std::endl;
        this->user = std::make_shared<routes::UserRoutes>(this->channel);
    }
}
