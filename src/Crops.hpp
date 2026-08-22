struct Crop
{
    v2 pos;
    v2 size;

    int health;

    bool infected;
};

#define CROPS_WIDTH 8
#define CROPS_HEIGHT 8
#define CROP_HEALTH 2

class CropManager
{
    public:
        Crop crops[CROPS_WIDTH * CROPS_HEIGHT];

        void infext_ctop_at_index(size_t index)
        {
            crops[index].health = CROP_HEALTH;
            crops[index].infected = true;
            m_crops[index] = true;
        }

        void init()
        {
            int x = -12;
            int y = 0;
            
            for(size_t i = 0; i < CROPS_WIDTH * CROPS_HEIGHT; i++)
            {
                x += 12;
                if(x >= CROPS_WIDTH * 12)
                {
                    x = 0;
                    y += 12;
                }

                crops[i].health = 0;
                crops[i].infected = false;
                crops[i].pos = {
                    (float) x + (RENDER_WIDTH - CROPS_WIDTH * 12) / 2,
                    (float) y + (RENDER_HEIGHT - CROPS_HEIGHT * 12) / 2
                };

                crops[i].size = {
                    11,
                    11
                };
            }
        }

        void render()
        {
            SDL_FRect DST, UV;
            for(size_t i = 0; i < CROPS_WIDTH * CROPS_HEIGHT; i++)
            {
                UV = SDL_FRect {
                    (float)(crops[i].infected ? 11 : 0),
                    0,

                    11,
                    11
                };
                
                DST = SDL_FRect {
                    (float)crops[i].pos.x,
                    (float)crops[i].pos.y,

                    11,
                    11
                };

                SDL_RenderTexture(renderer, asset_manager.get_texture("Crops"), &UV, &DST);

                SDL_FRect progress_bar_outline = SDL_FRect {
                    crops[0].pos.x,
                    crops[CROPS_WIDTH * CROPS_HEIGHT - 1].pos.y + 12,

                    CROPS_WIDTH * 12,
                    3
                };

                SDL_FRect progrss_bar = SDL_FRect {
                    crops[0].pos.x,
                    crops[CROPS_WIDTH * CROPS_HEIGHT - 1].pos.y + 12,

                    (SDL_clamp((float) m_infected_crops / (float)(CROPS_WIDTH * CROPS_HEIGHT * 0.8f), 0, 1)) * (CROPS_WIDTH * 12),
                    3
                };

                SDL_SetRenderDrawColor(renderer, 17, 17, 17, 255);
                SDL_RenderRect(renderer, &progress_bar_outline);
                SDL_RenderFillRect(renderer, &progrss_bar);
            }
        }

        void update()
        {
            m_infected_crops = 0;
            for(size_t i = 0; i < CROPS_WIDTH * CROPS_HEIGHT; i++)
            {
                if(crops[i].health <= 0)
                {
                    crops[i].infected = false;
                }

                m_infected_crops += crops[i].infected;
            }

            if(m_infected_crops > (CROPS_HEIGHT * CROPS_WIDTH) * 0.8f)
            {
                scene_manager.begin_game_state(game_ending);
            }

            timer += fixed_delta_time;
            if(timer >= update_rate)
            {
                timer = 0;
            }else
            {
                return;
            }

            for(int i = 0; i < CROPS_WIDTH * CROPS_HEIGHT; i++)
            {
                if(crops[i].infected && m_crops[i] && SDL_randf() < 0.7f)
                {
                    if(i % CROPS_WIDTH != 0)
                    {
                        crops[i - 1].infected = true;
                    }

                    if(i % CROPS_WIDTH != CROPS_WIDTH - 1)
                    {
                        crops[i + 1].infected = true;
                    }

                    if(i + CROPS_WIDTH < (CROPS_WIDTH * CROPS_HEIGHT) - 1)
                    {
                        crops[i + CROPS_WIDTH].infected = true;
                    }
                    
                    if(i - CROPS_WIDTH > 0)
                    {
                        crops[i - CROPS_WIDTH].infected = true;
                    }
                }
            }

            for(size_t i = 0; i < CROPS_WIDTH * CROPS_HEIGHT; i++)
            {
                if(!m_crops[i] && crops[i].infected)
                {
                    crops[i].health = CROP_HEALTH;
                }

                m_crops[i] = crops[i].infected;
            }
        }

    private:
        int m_infected_crops = 0;
        bool m_crops[CROPS_WIDTH * CROPS_HEIGHT];

        float timer = 0;
        float update_rate = 5.0f;
};