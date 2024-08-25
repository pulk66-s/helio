#include <unistd.h>
#include "Graphic.hpp"
#include "Api/BackendApi.hpp"
#include "Api/Routes/User.hpp"
#include "Api/Data/User.hpp"
#include "Game/Session.hpp"

int launch_game(void)
{
    api::routes::UserRoutes user;
    game::Session session;

    // launch_graphic(session);
    user.getMy("LLLL", [](api::data::user::GetMyResponse callback) {
        std::cout << "GOOD" << std::endl;
    });
    return user.run();
}
