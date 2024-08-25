#include "Api/BackendApi.hpp"

namespace api
{
    BackendApi::BackendApi() : RabbitMQ("helio", "heliopwd")
    {
    }
}
