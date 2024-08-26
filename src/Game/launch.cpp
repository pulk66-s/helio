#include <unistd.h>
#include "Graphic.hpp"
#include "Api/BackendApi.hpp"
#include "Api/Routes/User.hpp"
#include "Api/Data/User.hpp"
#include "Game/Session.hpp"

int launch_game(void)
{
    std::shared_ptr<game::Session> session = std::make_shared<game::Session>();

    std::cout << "before" << std::endl;
    session->init();
    std::cout << "mid" << std::endl;
    session->api.run();
    std::cout << "after" << std::endl;
    launch_graphic(session);
    session->api.stop();
    return 0;
}
