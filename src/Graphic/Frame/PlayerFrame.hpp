#pragma once

#include "Graphic/Frame/AFrame.hpp"
#include "Game/Session.hpp"
#include "Graphic/Text.hpp"
#include <memory>

namespace graphic::frame
{
    class PlayerFrame : public AFrame
    {
    private:
        std::shared_ptr<game::Session> session;
        std::unique_ptr<Text> experience;
        std::unique_ptr<Text> gold;
        std::unique_ptr<Text> crystal;
        std::unique_ptr<Text> is_admin;
        std::unique_ptr<Text> uuid;
        std::unique_ptr<Text> created_at;
        std::unique_ptr<Text> discord_id;
        std::unique_ptr<Text> level;
        std::unique_ptr<Text> experience_to_next_level;

        void updateData();

    public:
        PlayerFrame(std::shared_ptr<game::Session> session);
        void update();
        void init();
        void destroy();
    };
} // namespace graphic::frame
