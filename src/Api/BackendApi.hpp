#pragma once

#include "Api/RabbitMQ.hpp"
#include "Api/Routes/User.hpp"

namespace api
{
    class BackendApi : public RabbitMQ
    {
    private:
    public:
        std::shared_ptr<routes::UserRoutes> user;

        BackendApi();
    };
} // namespace api
