#include "Graphic/Frame/PlayerFrame.hpp"

namespace graphic::frame
{
    PlayerFrame::PlayerFrame(std::shared_ptr<game::Session> session)
    {
        this->experience = std::make_unique<Text>("Unknown", true);
        this->gold = std::make_unique<Text>("Unknown", true);
        this->crystal = std::make_unique<Text>("Unknown", true);
        this->is_admin = std::make_unique<Text>("Unknown", true);
        this->uuid = std::make_unique<Text>("Unknown", true);
        this->created_at = std::make_unique<Text>("Unknown", true);
        this->discord_id = std::make_unique<Text>("Unknown", true);
        this->level = std::make_unique<Text>("Unknown", true);
        this->experience_to_next_level = std::make_unique<Text>("Unknown", true);
        this->session = session;
    }

    void PlayerFrame::init()
    {
        this->experience->init();
        this->gold->init();
        this->crystal->init();
        this->is_admin->init();
        this->uuid->init();
        this->created_at->init();
        this->discord_id->init();
        this->level->init();
        this->experience_to_next_level->init();
    }

    void PlayerFrame::destroy()
    {
        this->experience->destroy();
        this->gold->destroy();
        this->crystal->destroy();
        this->is_admin->destroy();
        this->uuid->destroy();
        this->created_at->destroy();
        this->discord_id->destroy();
        this->level->destroy();
        this->experience_to_next_level->destroy();
    }

    void PlayerFrame::updateData()
    {
        this->experience->setValue(this->session->getPlayer()->getExperience());
        this->gold->setValue(this->session->getPlayer()->getGold());
        this->crystal->setValue(this->session->getPlayer()->getCrystal());
        this->is_admin->setValue(this->session->getPlayer()->getIsAdmin());
        this->uuid->setValue(this->session->getPlayer()->getUuid());
        this->created_at->setValue(this->session->getPlayer()->getCreatedAt());
        this->discord_id->setValue(this->session->getPlayer()->getDiscordId());
        this->level->setValue(this->session->getPlayer()->getLevel());
        this->experience_to_next_level->setValue(this->session->getPlayer()->getExperienceToNextLevel());
    }

    void PlayerFrame::update()
    {
        if (!this->updateStart())
            return;
        this->updateData();
        this->experience->update();
        this->gold->update();
        this->crystal->update();
        this->is_admin->update();
        this->uuid->update();
        this->created_at->update();
        this->discord_id->update();
        this->level->update();
        this->experience_to_next_level->update();
        this->updateEnd();
    }
} // namespace graphic::frame
