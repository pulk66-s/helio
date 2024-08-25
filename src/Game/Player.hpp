#pragma once

#include <string>

namespace game
{
    class Player
    {
    private:
        std::string discord_id;

    public:
        Player(std::string discord_id);
    };
} // namespace game
