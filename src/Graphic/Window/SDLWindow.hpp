#pragma once

#include "Graphic/Window/IWindow.hpp"
#include "Graphic/imgui.hpp"
#include "Graphic/Color.hpp"
#include "SDL2.hpp"
#include <iostream>

namespace graphic
{
    class SDLWindow : public graphic::IWindow
    {
    protected:
        SDL_WindowFlags window_flags = (SDL_WindowFlags)(SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
        SDL_Window *window = nullptr;
        SDL_Renderer *renderer = nullptr;
        bool isDone = false;
        Color color;
        ImGuiIO io;

    public:
        SDLWindow();
        bool exit();
        void init(std::string title, int width, int height);
        void destroy();
        void checkEvents();
        void updateStart();
        void updateEnd();
    };
};
