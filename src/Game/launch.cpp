#include <unistd.h>
#include "Graphic.hpp"
#include "Api/BackendApi.hpp"

int launch_game(void)
{
    api::BackendApi api;

    api.run();
    usleep(3 * 1000000);
    api.call("user.rpc.get_my_user", "{ \"payload\": {}, \"discord_id\": \"helio_game\" }");
    // launch_graphic();
    return 0;
}
