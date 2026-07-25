#pragma once

struct Input_axis
{
    v2 axis;
    SDL_Scancode horizontal_positive;
    SDL_Scancode horizontal_negative;

    SDL_Scancode vertical_positive;
    SDL_Scancode vertical_negative;

    void Update()
    {
        axis.x = SDL_GetKeyboardState(NULL)[horizontal_positive] - SDL_GetKeyboardState(NULL)[horizontal_negative];
        axis.y = SDL_GetKeyboardState(NULL)[vertical_positive] - SDL_GetKeyboardState(NULL)[vertical_negative];
    }
};

class InputManager
{
    public:
        bool capture_mouse = false;

        v2 mouse_position = v2_zero;
        v2 mouse_delta = v2_zero;

        bool left_mouse_down = false;
        bool right_mouse_down = false;
        bool middle_mouse_down = false;
        
        void Update()
        {
            if(capture_mouse)
            {
                SDL_HideCursor();
                SDL_WarpMouseInWindow(window, window_width / 2, window_height / 2);
            }else
            {
                SDL_ShowCursor();
            }

            SDL_MouseButtonFlags MFlags = SDL_GetMouseState(&mouse_position.x, &mouse_position.y);
            MFlags = SDL_GetRelativeMouseState(&mouse_delta.x, &mouse_delta.y);

            mouse_position.x /= (float)window_width;
            mouse_position.y /= (float)window_height;

            mouse_position.x *= RENDER_WIDTH;
            mouse_position.y *= RENDER_HEIGHT;

            right_mouse_down = (MFlags & SDL_BUTTON_RMASK);
            left_mouse_down = (MFlags & SDL_BUTTON_LMASK);
            middle_mouse_down = (MFlags & SDL_BUTTON_MMASK);

            for(auto& pair : m_inputs)
            {
                pair.second.Update();
            }
        }

        v2 Get_axis(std::string key)
        {
            if(m_inputs.find(key) != m_inputs.end())
            {
                return m_inputs[key].axis;
            }
            else
            {
                std::cerr << "No input axis found with key: " << key << std::endl;
                return v2_zero;
            }
        }

        void Add_axis(std::string key, SDL_Scancode hp, SDL_Scancode hn, SDL_Scancode vp, SDL_Scancode vn)
        {
            Input_axis axis;
            axis.horizontal_negative = hn;
            axis.horizontal_positive = hp;

            axis.vertical_negative = vn;
            axis.vertical_positive = vp;

            m_inputs[key] = axis;
        }

    private:
        std::map<std::string, Input_axis> m_inputs;
};