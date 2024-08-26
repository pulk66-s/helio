#pragma once

#include "Graphic/Frame/AFrame.hpp"
#include "Game/Session.hpp"
#include "Graphic/Text.hpp"
#include "Graphic/Table.hpp"
#include <memory>

namespace graphic::frame
{
    class PlayerFrame : public AFrame
    {
    private:
        std::shared_ptr<game::Session> session;
        Table infos;

        void updateData();

    public:
        PlayerFrame(std::shared_ptr<game::Session> session);
        void update();
        void init();
        void destroy();
    };
} // namespace graphic::frame
