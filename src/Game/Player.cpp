#include "Game/Player.hpp"

namespace game
{
    Player::Player(std::string discord_id)
    {
        this->discord_id = discord_id;
    }

    Player::Player(api::data::user::GetMyResponse res)
    {
        this->experience = res.experience;
        this->gold = res.gold;
        this->crystal = res.crystal;
        this->is_admin = res.is_admin;
        this->uuid = res.uuid;
        this->created_at = res.created_at;
        this->discord_id = res.discord_id;
        this->level = res.level;
        this->experience_to_next_level = res.experience_to_next_level;
    }
} // namespace game
