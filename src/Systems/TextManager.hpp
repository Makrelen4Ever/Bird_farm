class TextManager
{
    public:
        //Parsing the image into a usable font
        void Init()
        {
            font_texture = IMG_LoadTexture(renderer, "Assets/Font/Font.png");
            SDL_SetTextureScaleMode(font_texture, SDL_SCALEMODE_PIXELART);

            int x = -10;
            int y = 0;

            for(size_t i = 0; i < alphabet.length(); i++)
            {
                if(alphabet[i] == '\\')
                {
                    continue;
                }

                x += 5;
                if(x >= 125)
                {
                    x = 0;
                    y += 7;
                }

                UVs[alphabet[i]] = SDL_FRect {
                    (float)x,
                    (float)y,

                    5,
                    7
                };
            }
        }

        void Exit()
        {
            SDL_DestroyTexture(font_texture);
        }


        void render_text(std::string input_text, v2 pos, int overflow_x)
        {
            int x_pos = 0;
            int y_pos = 0;

            int spacing = 5;
            for(auto &ch : input_text)
            {
                spacing = 5;

                if(ch == '=' || ch == 'J' || ch == 'L' || ch == 'S' || ch == 'c' || ch == 's' || ch == '{' || ch == '}')
                {
                    spacing = 4;
                }

                if(ch == '\"' || ch == '/' || ch == 'j' || ch == 'f' || ch == '[' || ch == ']' || ch == 't' || ch == '(' || ch == ')' || ch == '1')
                {
                    spacing = 3;
                }

                if(ch == '!' || ch == ',' || ch == '.' || ch == 'I' || ch == 'i' || ch == ':' || ch == ';' || ch == 'l')
                {
                    spacing = 2;
                }

                if(ch == '\'' || ch == '|' || ch == ',')
                {
                    spacing = 1;
                }

                SDL_FRect dst = SDL_FRect {
                    pos.x + x_pos,
                    pos.y + y_pos,

                    (float)spacing,
                    7
                };

                SDL_RenderTexture(renderer, font_texture, &UVs[ch], &dst);

                x_pos += spacing + 1;
                if(x_pos >= overflow_x)
                {
                    x_pos = 0;
                    y_pos += 7;
                }
            }
        }

    private:
        SDL_Texture* font_texture;
        std::map<char, SDL_FRect> UVs;
        std::string alphabet = "!\"#¤%&\'() |,-./0123456789:;<=>?ABCDEFGHIJKLMNOPQRSTUVWXYZ[]_abcdefghijklmnopqrstuvwxyz{}";
};