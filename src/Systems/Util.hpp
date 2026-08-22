void image_button(SDL_FRect* DST, SDL_FRect* UV, std::string texture, void (*func)())
{
    SDL_RenderTexture(renderer, asset_manager.get_texture(texture), UV, DST);
 
    if(AABB(v2 {DST->x, DST->y}, v2 {DST->w, DST->h}, input.mouse_position, v2 {1, 1}) && input.left_mouse_down)
    {
        func();
    }
};

void text_button(v2 pos, std::string text, void(*func)())
{
    SDL_FRect area = text_manager.get_text_area(text, pos, INT16_MAX);
    if(AABB(v2 {area.x, area.y}, v2 {area.w, area.h}, input.mouse_position, v2 {1, 1}))
    {
        if(input.left_mouse_down)
        {
            func();
        }

        text_manager.render_text(text, pos, INT16_MAX, FontColor::Light);
        return;
    }

    text_manager.render_text(text, pos, INT16_MAX, FontColor::Dark);
}