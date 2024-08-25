#pragma once

#include "Api/RabbitMQ.hpp"

namespace api
{
    class BackendApi : public RabbitMQ
    {
    public:
        BackendApi();
    };
} // namespace api
