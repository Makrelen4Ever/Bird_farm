#include "GameConstants.h"

MIX_Track** background_music;

#include "Crops.hpp"
CropManager crop_manager;

#include "Bird.hpp"

#include "Player.hpp"
Player player;

#include "GameStates.hpp"
void start()
{
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    asset_manager.load_texture("Crops", "Assets/Crops.png", SDL_SCALEMODE_PIXELART);
    asset_manager.load_texture("Crosshair", "Assets/Crosshair.png", SDL_SCALEMODE_PIXELART);
    asset_manager.load_texture("Bird", "Assets/Bird.png", SDL_SCALEMODE_PIXELART);
    asset_manager.load_texture("Lost", "Assets/Lost.png", SDL_SCALEMODE_PIXELART);
    asset_manager.load_texture("Dithering", "Assets/Dithering.png", SDL_SCALEMODE_PIXELART);

    asset_manager.load_audio("Fire_1", "Assets/Fire_1.wav");
    asset_manager.load_audio("Fire_2", "Assets/Fire_2.wav");
    asset_manager.load_audio("Fire_3", "Assets/Fire_3.wav");

    asset_manager.load_audio("Background_music", "Assets/Fire_1");
    background_music = sound_manager.play_sound(asset_manager.get_audio("Background_music"));
    MIX_SetTrackLoops(*background_music, INT_MAX);

    scene_manager.add_render(GameState::game_starting, Game::render_start);
    scene_manager.add_render(GameState::game_running, Game::render_game);
    scene_manager.add_render(GameState::game_ending, Game::render_end);

    scene_manager.add_update(GameState::game_running, Game::update_game);

    crop_manager.init();
}

void fixed_update()
{ 
    scene_manager.fixed_update();
}

void update()
{
    scene_manager.update();
}

void exit()
{
    
}