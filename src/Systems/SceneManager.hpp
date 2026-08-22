class SceneManager
{
    public:
        GameState current_game_state = game_starting;

    public:
        void begin_game_state(GameState game_state_target)
        {
            if(!m_has_changed_state || game_state_target == current_game_state)
            {
                return;
            }

            m_transition_timer_start = SDL_GetTicks();
            m_target_state = game_state_target;
            m_has_changed_state = false;
        }

        void update()
        {
            //Render functions
            if(m_renders.find(current_game_state) != m_renders.end() && m_renders[current_game_state] != nullptr)
            {
                m_renders[current_game_state]();
            }

            //Dithering
            src.x = floorf((float)(SDL_GetTicks() - m_transition_timer_start) / 250.0f) * 4.0f;

            if(src.x < 32.0f)
            {
                SDL_RenderTextureTiled(renderer, asset_manager.get_texture("Dithering"), &src, 1, nullptr);
            }
            
            if(!m_has_changed_state && src.x >= 16.0f)
            {
                m_has_changed_state = true;
                current_game_state = m_target_state;
                
                if(m_starts.find(current_game_state) != m_starts.end() && m_starts[current_game_state] != nullptr)
                {
                    m_starts[current_game_state]();
                }
            }
        }

        void fixed_update()
        {
            if(m_updates.find(current_game_state) != m_updates.end() && m_updates[current_game_state] != nullptr)
            {
                m_updates[current_game_state]();
            }
        }

        void add_update(GameState key, void (*func)())
        {
            m_updates[key] = func;
        }

        void add_render(GameState key, void (*func)())
        {
            m_renders[key] = func;
        }

        void add_start(GameState key, void (*func)())
        {
            m_starts[key] = func;
        }

    private:
        //Dithering
        SDL_FRect src = SDL_FRect { 0, 0, 4, 4 };
        Uint64 m_transition_timer_start = -1000;
        GameState m_target_state = game_starting;
        bool m_has_changed_state = true;

        //Scene management
        std::map<GameState, void (*)()> m_starts;
        std::map<GameState, void (*)()> m_updates;
        std::map<GameState, void (*)()> m_renders;
};