#pragma once

#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"

class GUI {

public:
    GUI(SDL_Window* windowObj, SDL_Renderer* rendererObj) : window(windowObj), renderer(rendererObj) {
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
       
        ImGui::StyleColorsDark();
        ImGuiStyle& style = ImGui::GetStyle();
        style.ScaleAllSizes(1.0f);        // Bake a fixed style scale. (until we have a solution for dynamic style scaling, changing this requires resetting Style + calling this again)
        style.FontScaleDpi = 1.0f;        // Set initial font scale. (in docking branch: using io.ConfigDpiScaleFonts=true automatically overrides this for every window depending on the current monitor)
        ImGui_ImplSDL3_InitForSDLRenderer(windowObj, rendererObj);
        ImGui_ImplSDLRenderer3_Init(rendererObj);
    }


    void end() {
        ImGui_ImplSDLRenderer3_Shutdown();
        ImGui_ImplSDL3_Shutdown();
        ImGui::DestroyContext();
    }

    void pollEvents(SDL_Event &event) {
        ImGui_ImplSDL3_ProcessEvent(&event);
    }

    void newFrame() {

        ImGui_ImplSDLRenderer3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();
    }

    void render() {
        ImGui::Render();
        ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), renderer);
    }

    void print(int windowIndex, const char* text, ...) {
         va_list args;
        va_start(args, text);
        
        //char windowTitle[256];
        //snprintf(windowTitle, sizeof(windowTitle), "Info%d", windowIndex);
        ImGui::Begin("windowTitle");
        ImGui::TextV(text, args);
        ImGui::End();
        va_end(args);
    }

private:
    SDL_Renderer* renderer;
    SDL_Window* window;

};