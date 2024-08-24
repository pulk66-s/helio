#include "Graphic/Window/SDLWindow.hpp"

namespace graphic
{
    SDLWindow::SDLWindow() {}

    bool SDLWindow::exit()
    {
        return this->isDone;
    }

    void SDLWindow::init(std::string title, int width, int height)
    {
        this->color = {.r = 0, .g = 0, .b = 0, .a = 0};
        this->io = ImGui::GetIO();
        this->io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard; // Enable Keyboard Controls
        this->io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;  // Enable Gamepad Controls
        ImGui::StyleColorsDark();
        this->window = SDL_CreateWindow(title.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, window_flags);
        this->renderer = SDL_CreateRenderer(this->window, -1, SDL_RENDERER_PRESENTVSYNC | SDL_RENDERER_ACCELERATED);
        ImGui_ImplSDL2_InitForSDLRenderer(this->window, this->renderer);
        ImGui_ImplSDLRenderer2_Init(this->renderer);
    }

    void SDLWindow::destroy()
    {
        SDL_DestroyRenderer(this->renderer);
        SDL_DestroyWindow(this->window);
    }

    void SDLWindow::checkEvents(void)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            ImGui_ImplSDL2_ProcessEvent(&event);
            if (event.type == SDL_QUIT)
                this->isDone = true;
            if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_CLOSE && event.window.windowID == SDL_GetWindowID(window))
                this->isDone = true;
        }
    }

    void SDLWindow::updateStart()
    {
        ImGui_ImplSDLRenderer2_NewFrame();
        ImGui_ImplSDL2_NewFrame();
        ImGui::NewFrame();
    }

    void SDLWindow::updateEnd()
    {
        ImGui::Render();
        SDL_RenderSetScale(this->renderer, this->io.DisplayFramebufferScale.x, this->io.DisplayFramebufferScale.y);
        SDL_SetRenderDrawColor(this->renderer, this->color.r, this->color.g, this->color.b, this->color.a);
        SDL_RenderClear(this->renderer);
        ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), this->renderer);
        SDL_RenderPresent(this->renderer);
    }
};
