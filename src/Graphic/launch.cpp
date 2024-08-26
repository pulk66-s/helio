#include "Graphic/Window/IWindow.hpp"
#include "Graphic/Window/GameWindow.hpp"
#include "Graphic.hpp"
#include "SDL2.hpp"
#include <memory>

void launch_graphic(std::shared_ptr<game::Session> session)
{
    std::shared_ptr<graphic::IWindow> win = std::make_unique<graphic::window::GameWindow>(session);

    win->init("Helio", 1280, 720);
    while (!win->exit())
    {
        win->checkEvents();
        win->update();
    }
    win->destroy();
}
