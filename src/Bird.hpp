struct Bird
{
    SDL_FlipMode flip_mpde = SDL_FLIP_NONE;
    v2 pos = v2_zero;
    v2 size = v2_zero;

    v2 vel = v2_zero;
    v2 target_pos = v2_zero;
    size_t target_index = 0;
    
    bool flying = false;
    bool down = false;

    SDL_FRect UV = SDL_FRect {
        0,
        0,

        0,
        0
    };

    float animation_timer = 0;

    void init()
    {
        int a = SDL_rand(360);
        int d = 200;

        size = {
            6,
            6
        };
        
        pos = v2::from_angle((float) a) * d;
        target_index = SDL_rand(CROPS_WIDTH * CROPS_HEIGHT) - 1;
        target_pos = crop_manager.crops[target_index].pos + v2 {2, 2};
        vel = (target_pos - pos).normalized() * 20;
    
        flying = true;
        down = false;
    }

    void update()
    {
        if(flying)
        {
            vel = (target_pos - pos).normalized() * 20;
            pos += vel * fixed_delta_time;

            if(AABB(pos, size, crop_manager.crops[target_index].pos, crop_manager.crops[target_index].size))
            {
                flying = false;
            }

            for(size_t i = 0; i < CROPS_WIDTH * CROPS_HEIGHT; i++)
            {
                Crop* temp_crop = &crop_manager.crops[i];
                if(temp_crop->infected)
                {
                    continue;
                }

                if(AABB(pos, size, temp_crop->pos, temp_crop->size))
                {
                    temp_crop->health = 2;
                    temp_crop->infected = true;
                }
            }
        }else
        {
            animation_timer -= fixed_delta_time;
            if(animation_timer <= 0)
            {
                if(down)
                {
                    animation_timer = SDL_randf() * 2.0f;
                    down = false;
                }else
                {
                    animation_timer = 0.1f;
                    down = true;
                }
            } 
        }
    }

    void render()
    {
        UV = SDL_FRect
        {
            (flying ? 0.0f : (down ? 6.0f : 12.0f)),
            0,

            6,
            6,
        };

        SDL_FRect DST = SDL_FRect {
            floorf(pos.x),
            floorf(pos.y),

            size.x,
            size.y
        };

        flip_mpde = (vel.x > 0 ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
        SDL_RenderTextureRotated(renderer, asset_manager.get_texture("Bird"), &UV, &DST, 0, nullptr, flip_mpde);
    }
};

std::vector<Bird> birds;
float bird_spawn_rate = 2.0f;
float bird_spawn_timer = 0;