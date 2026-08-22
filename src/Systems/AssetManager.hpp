#pragma once

class AssetManager
{
    public:
        //Loads texture into the private map, in order to fetch it later with get_texture
        bool load_texture(std::string key, std::string path, SDL_ScaleMode scale_mode)
        {
            SDL_Texture* texture = IMG_LoadTexture(renderer, path.c_str());
            if(texture != nullptr)
            {
                SDL_SetTextureScaleMode(texture, scale_mode);
                m_textures[key] = texture;

                return true;
            }

            std::cerr << "Couldn't load texture at path: " << path << std::endl;
            return false;
        }

        //Chekcs if the private map contains the texture, ortherwise returns a NULL texture
        SDL_Texture* get_texture(std::string key)
        {
            if(m_textures.find(key) != m_textures.end() && m_textures[key] != nullptr)
            {
                return m_textures[key];
            }
            else
            {
                if(m_textures.find("NULL") == m_textures.end() || m_textures["NULL"] == nullptr)
                {
                    if(!load_texture("NULL", "Assets/Textures/NULL.png", SDL_SCALEMODE_NEAREST))
                    {
                        std::cerr << "Couldn't load NULL texture" << std::endl;
                        return nullptr;
                    }
                }
                
                return m_textures["NULL"];
            }
        }

        void unload_texture(std::string key)
        {
            if(m_textures.find(key) != m_textures.end())
            {
                SDL_DestroyTexture(m_textures[key]);
                m_textures.erase(key);
            }
        }

        void unload_all_textures()
        {
            for(auto& pair : m_textures)
            {
                SDL_DestroyTexture(pair.second);
            }
            m_textures.clear();
        }

        bool load_audio(std::string key, std::string path)
        {
            MIX_Audio* audio = MIX_LoadAudio(mixer, path.c_str(), false);
            if(audio != nullptr)
            {
                m_audios[key] = audio;
                return true;
            }

            return false;
        }

        MIX_Audio* get_audio(std::string key)
        {
            if(m_audios.find(key) != m_audios.end() && m_audios[key] != nullptr)
            {
                return m_audios[key];
            }

            std::cerr << "Couldn't fetch requested sound: " << key << std::endl;
            return nullptr;
        }

        void unload_audio(std::string key)
        {
            if(m_audios.find(key) != m_audios.end())
            {
                MIX_DestroyAudio(m_audios[key]);
                m_audios.erase(key);
            }
        }

        void unload_all_audio()
        {
            for(auto& pair : m_audios)
            {
                MIX_DestroyAudio(pair.second);
            }
            m_audios.clear();
        }

    private:
        std::map<std::string, SDL_Texture*> m_textures;
        std::map<std::string, MIX_Audio*> m_audios;
};