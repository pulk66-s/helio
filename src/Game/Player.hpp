#pragma once

#include <string>
#include "Api/Data/User.hpp"

namespace game
{
    class Player
    {
    private:
        int experience;
        std::size_t gold;
        std::size_t crystal;
        bool is_admin;
        std::string uuid;
        std::string created_at;
        std::string discord_id;
        int level;
        int experience_to_next_level;

    public:
        Player(std::string discord_id);
        Player(api::data::user::GetMyResponse res);

        int getExperience() { return this->experience; };
        void setExperience(int experience) { this->experience = experience; };

        std::size_t getGold() { return this->gold; };
        void setGold(std::size_t gold) { this->gold = gold; };

        std::size_t getCrystal() { return this->crystal; };
        void setCrystal(std::size_t crystal) { this->crystal = crystal; };

        bool getIsAdmin() { return this->is_admin; };
        void setIsAdmin(bool is_admin) { this->is_admin = is_admin; };

        std::string getUuid() { return this->uuid; };
        void setUuid(std::string uuid) { this->uuid = uuid; };

        std::string getCreatedAt() { return this->created_at; };
        void setCreatedAt(std::string created_at) { this->created_at = created_at; };

        std::string getDiscordId() { return this->discord_id; };
        void setDiscordId(std::string discord_id) { this->discord_id = discord_id; };

        int getLevel() { return this->level; };
        void setLevel(int level) { this->level = level; };

        int getExperienceToNextLevel() { return this->experience_to_next_level; };
        void setExperienceToNextLevel(int experience_to_next_level) { this->experience_to_next_level = experience_to_next_level; };
    };
} // namespace game
