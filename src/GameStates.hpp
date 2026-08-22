class Game {
    private:
        static void begin_game()
        {
            scene_manager.begin_game_state(game_running);

            crop_manager.init();
            birds.clear();
            bird_spawn_timer = 0;
            bird_spawn_rate = 2;
        }

    public:
        static void render_start()
        {
            SDL_FRect area = text_manager.get_text_area("Begin game", v2_zero, 1000);
            text_button(screen_center - v2 {area.w / 2, area.h / 2}, "Start game", Game::begin_game);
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
            SDL_FRect area = text_manager.get_text_area("Game over", v2_zero, 1000);
            text_manager.render_text("Game over", screen_center - v2 {area.w / 2, area.h / 2}, 1000, FontColor::Dark);
            
            area = text_manager.get_text_area("Restart", v2_zero, 1000);
            text_button(screen_center - v2 {area.w / 2, area.h / 2 - 8}, "Restart", Game::begin_game);
        }
};