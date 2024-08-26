#include "Game/Session.hpp"

namespace game
{
    void Session::setPlayer(Player player)
    {
        *this->player = player;
    }
} // namespace game
