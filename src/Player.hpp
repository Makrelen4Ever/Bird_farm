class Player
{
    public:
        v2 pos = v2_zero;
        float reload_time = 0.2f;

        void update()
        {
            pos = input.mouse_position - v2 {
                2,
                2
            };

            m_reload_timer += fixed_delta_time;
            if(m_reload_timer >= reload_time)
            {
                m_reload_timer = reload_time;

                m_is_reloading = false;
                m_can_fire = true;
            }else
            {
                m_is_reloading = true;
                m_can_fire = false;
            }

            m_has_shot = input.left_mouse_down && m_has_shot;

            m_rotation = (m_reload_timer / reload_time) * 360;

            if(input.left_mouse_down && !m_has_shot && m_can_fire)
            {
                std::string key = "Fire_";
                key.append(std::to_string(SDL_rand(3) + 1));
                MIX_Track** fire_sfx = sound_manager.play_sound(asset_manager.get_audio(key));
                MIX_SetTrackGain(*fire_sfx, sfx_volume);

                m_reload_timer = 0;
                m_has_shot = true;

                for(size_t i = 0; i < CROPS_WIDTH * CROPS_HEIGHT; i++)
                {
                    Crop* temp_crop = &crop_manager.crops[i];

                    if(temp_crop->infected)
                    {
                        if(AABB(pos, v2 {5, 5}, temp_crop->pos, temp_crop->size))
                        {
                            temp_crop->health--;
                        }
                    }
                }

                for(size_t i = 0; i < birds.size(); i++)
                {
                    Bird* bird = &birds[i];
                    if(AABB(pos, v2 {5, 5}, bird->pos, bird->size))
                    {
                        birds.erase(birds.begin() + i);
                    }
                }
            }
        }

        void render()
        {
            SDL_FRect DST = SDL_FRect {
                floorf(pos.x),
                floorf(pos.y),

                5,
                5
            };

            SDL_RenderTextureRotated(renderer, asset_manager.get_texture("Crosshair"), nullptr, &DST, m_rotation, nullptr, SDL_FLIP_NONE);
        }

    private:
        bool m_is_reloading = false;
        bool m_can_fire = false;
        bool m_has_shot = false;

        float m_rotation = 0;
        float m_reload_timer = 0;
};