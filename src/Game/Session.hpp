#pragma once

#include "Game/Player.hpp"
#include <memory>

namespace game
{
    class Session
    {
    private:
        std::unique_ptr<Player> player = nullptr;
    };
} // namespace game
