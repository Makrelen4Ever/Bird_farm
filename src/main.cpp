#include <iostream>

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_mixer/SDL_mixer.h>

#include "ImGUI/imgui.h"
#include "ImGUI/imgui_impl_sdl3.h"
#include "ImGUI/imgui_impl_sdlrenderer3.h"

#include "Systems/EngineConstants.h"

#include "Systems/Util.hpp"
#include "Game.hpp"

Uint64 last_tick;
int main(int argc, const char** argv)
{
    MIX_Init();
    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS);    

    window = SDL_CreateWindow("Game", RENDER_WIDTH * RENDER_SCALE, RENDER_HEIGHT * RENDER_SCALE, 0);
    renderer = SDL_CreateRenderer(window, NULL);
    mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, NULL);

    SDL_Texture* render_texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_ARGB32,
        SDL_TEXTUREACCESS_TARGET,
        RENDER_WIDTH,
        RENDER_HEIGHT
    );
    SDL_SetTextureScaleMode(render_texture, SDL_SCALEMODE_PIXELART);

    start();

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    ImGui::StyleColorsDark();

    ImGui_ImplSDL3_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer3_Init(renderer);

    SDL_Event window_event;
    while(1)
    {
        if(SDL_PollEvent(&window_event))
        {
            ImGui_ImplSDL3_ProcessEvent(&window_event);
            if(window_event.type == SDL_EVENT_QUIT)
            {
                break;
            }
        }

        if(SDL_GetKeyboardState(NULL)[SDL_SCANCODE_ESCAPE])
        {
            break;
        }

        SDL_GetWindowSize(window, &window_width, &window_height);

        delta_time = (SDL_GetTicks() - last_tick) / 1000.0f;
        total_time += delta_time;
        if(delta_time <= target_frame_time)
        {
            continue;
        }
        last_tick = SDL_GetTicks();

        window_center = v2 {
            (float) window_width / 2,
            (float) window_height / 2
        };

        input.Update();
    
        physics_tick += delta_time * time_scale;
        while(physics_tick >= fixed_delta_time)
        {
            physics_tick -= fixed_delta_time;
            fixed_update();
        }

        ImGui_ImplSDLRenderer3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();

        SDL_SetRenderTarget(renderer, render_texture);
        SDL_SetRenderDrawColor(renderer, 255, 0, 17, 255);
        SDL_RenderClear(renderer);

        //Render stuff
        update();

        SDL_SetRenderTarget(renderer, NULL);
        SDL_RenderTexture(renderer, render_texture, nullptr, nullptr);

        ImGui::Render();
        ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), renderer);

        SDL_RenderPresent(renderer);
        SDL_RenderClear(renderer);
    }

    exit();
    asset_manager.unload_all_textures();
    asset_manager.unload_all_audio();

    SDL_DestroyTexture(render_texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();
}