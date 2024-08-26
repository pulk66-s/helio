#include "Graphic/Frame/PlayerFrame.hpp"

namespace graphic::frame
{
    PlayerFrame::PlayerFrame(std::shared_ptr<game::Session> session)
        : AFrame("session player infos", true), infos("player infos", 9, {"experience", "gold", "crystal", "is_admin", "uuid", "created_at", "discord_id", "level", "experience_to_next_level"})
    {
        this->session = session;
    }

    void PlayerFrame::init()
    {
        this->infos.update();
    }

    void PlayerFrame::destroy()
    {
        this->infos.destroy();
    }

    void PlayerFrame::updateData()
    {
        std::shared_ptr<game::Player> player = this->session->getPlayer();
        std::vector<std::string> vec = {std::to_string(player->getExperience()), std::to_string(player->getGold()),
                                        std::to_string(player->getCrystal()), player->getIsAdmin() ? "true" : "false",
                                        player->getUuid(), player->getCreatedAt(), player->getDiscordId(), std::to_string(player->getLevel()),
                                        std::to_string(player->getExperienceToNextLevel())};

        this->infos.updateRow(0, vec);
    }

    void PlayerFrame::update()
    {
        if (!this->updateStart())
            return;
        this->updateData();
        this->infos.update();
        this->updateEnd();
    }
} // namespace graphic::frame
