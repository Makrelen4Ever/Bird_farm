struct ImageButton
{
    ImageButton()
    {
        UV = new SDL_FRect();
        
        if(AABB(v2 {transform.x, transform.y}, v2 {transform.w, transform.h}, input.mouse_position, v2 {1, 1}))
        {
            if(!has_been_pressed)
            {
                for(auto& func : on_clicked)
                {
                    func();
                }
            }

            for(auto& func : on_hold)
            {
                func();
            }
            has_been_pressed = true;
        }else
        {
            if(has_been_pressed)
            {
                for(auto& func : on_release)
                {
                    func();
                }
            }

            has_been_pressed = false;
        }

        SDL_RenderTexture(renderer, asset_manager.get_texture(texture), UV, &transform);
    }

    ~ImageButton()
    {
        free(UV);
    }

    SDL_FRect transform;
    SDL_FRect* UV;
    std::string texture;

    std::vector<void (*)()> on_clicked;
    std::vector<void (*)()> on_hold;
    std::vector<void (*)()> on_release;
    bool has_been_pressed;

    void Update(){
        
    }

    void Render()
    {
        SDL_RenderTexture(renderer, asset_manager.get_texture(texture), UV, &transform);
    }
};

struct TextButton
{
    TextButton()
    {
        
    }

    ~TextButton()
    {

    }

    SDL_FRect transform;
    std::string text;

    std::vector<void (*)()> on_clicked;
    std::vector<void (*)()> on_hold;
    std::vector<void (*)()> on_release;
    bool has_been_pressed;

    void Update(){
        if(AABB(v2 {transform.x, transform.y}, v2 {transform.w, transform.h}, input.mouse_position, v2 {1, 1}))
        {
            if(!has_been_pressed)
            {
                for(auto& func : on_clicked)
                {
                    func();
                }
            }

            for(auto& func : on_hold)
            {
                func();
            }
            has_been_pressed = true;
        }else
        {
            if(has_been_pressed)
            {
                for(auto& func : on_release)
                {
                    func();
                }
            }

            has_been_pressed = false;
        }
    }

    void Render()
    {
        //Todo
    }
};