#include <unistd.h>
#include "Graphic.hpp"
#include "Api/BackendApi.hpp"
#include "Api/Routes/User.hpp"
#include "Api/Data/User.hpp"
#include "Game/Session.hpp"

int launch_game(void)
{
    api::routes::UserRoutes user;
    std::shared_ptr<game::Session> session = std::make_shared<game::Session>();

    launch_graphic(session);
    user.getMy("testUuid");
    std::cout << "before" << std::endl;
    user.run();
    std::cout << "after" << std::endl;
    return 0;
}
