#include "GameConstants.h"

#include "Crops.hpp"
CropManager crop_manager;

#include "Bird.hpp"
std::vector<Bird> birds;

#include "Player.hpp"
Player player;

#include "GameStates.hpp"
void start()
{
    asset_manager.load_texture("Crops", "Assets/Textures/Crops.png", SDL_SCALEMODE_PIXELART);
    asset_manager.load_texture("Crosshair", "Assets/Textures/Crosshair.png", SDL_SCALEMODE_PIXELART);
    asset_manager.load_texture("Bird", "Assets/Textures/Bird.png", SDL_SCALEMODE_PIXELART);
    asset_manager.load_texture("Lost", "Assets/Textures/Lost.png", SDL_SCALEMODE_PIXELART);
    asset_manager.load_texture("Dithering", "Assets/Textures/Dithering.png", SDL_SCALEMODE_PIXELART);

    asset_manager.load_audio("Fire_1", "Assets/Audio/Fire_1.wav");
    asset_manager.load_audio("Fire_2", "Assets/Audio/Fire_2.wav");
    asset_manager.load_audio("Fire_3", "Assets/Audio/Fire_3.wav");

    asset_manager.load_audio("Background_music", "Assets/Fire_1"); // Still working on composing some background music
    background_music = sound_manager.play_sound(asset_manager.get_audio("Background_music"));
    MIX_SetTrackLoops(*background_music, INT_MAX);

    //Adds function pointers to the scenemanager, in order for it to use the correct draw/update functions depending on the current game state.
    //See /Systems/EngineConstants.h for the GameStates
    scene_manager.add_render(GameState::game_starting, Game::render_start);
    scene_manager.add_render(GameState::game_running, Game::render_game);
    scene_manager.add_render(GameState::game_ending, Game::render_end);

    scene_manager.add_update(GameState::game_running, Game::update_game);
    
    text_manager.Init();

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
    text_manager.Exit();   
}