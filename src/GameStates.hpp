namespace Game {
    void render_start()
    {
        {
            ImGui::Begin("Settings");

            if(ImGui::Button("Begin game"))
            {
                scene_manager.begin_game_state(game_running);
            }

            ImGui::SliderFloat("Game volume", &global_volume, 0, 1);
            ImGui::SliderFloat("SFX volume - WIP", &sfx_volume, 0, 1);
            ImGui::SliderFloat("Music volume", &music_volume, 0, 1);

            MIX_SetMixerGain(mixer, global_volume);
            MIX_SetTrackGain(*background_music, 0);

            ImGui::End();
        }
    }

    static void render_game()
    {
        crop_manager.render();
        player.render();

        for(Bird& bird : birds)
        {
            bird.render();
        }
    }

    static void update_game()
    {
        crop_manager.update();
        player.update();

        for(Bird& bird : birds)
        {
            bird.update();
        }

        bird_spawn_timer += fixed_delta_time;
        if(bird_spawn_timer >= bird_spawn_rate)
        {
            bird_spawn_timer = 0;
            bird_spawn_rate *= 0.98f;

            Bird bird;
            bird.init();

            birds.push_back(bird);
        }
    }

    static void render_end()
    {
        SDL_RenderTexture(renderer, asset_manager.get_texture("Lost"), nullptr, nullptr);
    }
};