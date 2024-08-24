#include "Graphic/Window/IWindow.hpp"
#include "Graphic/Window/HelloWindow.hpp"
#include "SDL2.hpp"
#include <memory>

void launch_graphic(void)
{
    std::unique_ptr<graphic::IWindow> win = std::make_unique<graphic::HelloWindow>();

    win->init("Helio", 1280, 720);
    while (!win->exit())
    {
        win->checkEvents();
        win->update();
    }
    win->destroy();
}
