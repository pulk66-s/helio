#include <iostream>
#include "Graphic/Frame/HelloFrame.hpp"

namespace graphic::frame
{
    void HelloWorldFrame::init()
    {
    }

    void HelloWorldFrame::update()
    {
        if (!this->open)
            return;
        ImGui::Begin("Hello World", &this->open);
        ImGui::Text("This is some text");
        ImGui::End();
    }

    void HelloWorldFrame::destroy() {}
} // namespace graphic
