#include "SDL2.hpp"
#include "Game.hpp"
#include "Graphic.hpp"
#include "Graphic/imgui.hpp"
#include <iostream>

#if !SDL_VERSION_ATLEAST(2, 0, 17)
#error This backend requires SDL 2.0.17+ because of SDL_RenderGeometry() function
#endif

// Main code
int main(int, char **)
{
    // if (init_sdl2())
    //     return 1;
    std::cout << "main" << std::endl;
    launch_game();
    // ImGui_ImplSDLRenderer2_Shutdown();
    // ImGui_ImplSDL2_Shutdown();
    // ImGui::DestroyContext();
    return 0;
}