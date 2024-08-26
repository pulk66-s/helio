#include "Graphic/Frame/PlayerInventoryFrame.hpp"

namespace graphic::frame
{
    PlayerInventoryFrame::PlayerInventoryFrame()
        : AFrame("player inventory", true)
    {
    }

    void PlayerInventoryFrame::update()
    {
        if (!this->updateStart())
            return;
        this->updateEnd();
    }
} // namespace graphic::frame
