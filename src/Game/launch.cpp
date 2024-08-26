#include <unistd.h>
#include "Graphic.hpp"
#include "Api/BackendApi.hpp"
#include "Api/Routes/User.hpp"
#include "Api/Data/User.hpp"
#include "Game/Session.hpp"

int launch_game(void)
{
    std::shared_ptr<game::Session> session = std::make_shared<game::Session>();

    session->init();
    session->api.run();
    launch_graphic(session);
    session->api.stop();
    return 0;
}
