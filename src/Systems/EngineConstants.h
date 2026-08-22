#include <map>
#include <vector>
#include <math.h>

#define DEG2RAD 0.01745
#define RAD2DEG 57.2957

int window_width;
int window_height;

#define RENDER_SCALE 4
#define RENDER_WIDTH 180
#define RENDER_HEIGHT 240

SDL_Renderer* renderer = NULL;
SDL_Window* window = NULL;
MIX_Mixer* mixer = NULL;

float global_volume = 0.2f;

float delta_time = 0;
float total_time = 0;
float target_frame_time = 1.0f / 30.0f;

float time_scale = 1;
float physics_tick = 0;
float fixed_delta_time = 1.0f / 50.0f;

#include "Vector3.hpp"
#include "Vector2.hpp"
v3 v2_t_3(v2 v) { return {v.x, v.y, 0.0f}; }
v2 v3_t_2(v3 v) { return {v.x, v.y}; }

v2 screen_center = {RENDER_WIDTH / 2, RENDER_HEIGHT / 2};
v2 window_center = v2_zero;

enum GameState 
{
    game_starting,
    game_running,
    game_ending,
};

#include "AssetManager.hpp"
AssetManager asset_manager;

#include "InputManager.hpp"
InputManager input;

#include "SoundManager.hpp"
SoundManager sound_manager;

#include "SceneManager.hpp"
SceneManager scene_manager;

#include "TextManager.hpp"
TextManager text_manager;