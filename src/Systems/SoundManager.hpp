#define MAX_TRACKS 1024

class SoundManager
{
    public:
        MIX_Track** play_sound(MIX_Audio* audio)
        {
            for(size_t i = 0; i < MAX_TRACKS; i++)
            {
                if(!m_track_active[i])
                {
                    MIX_Track* track = MIX_CreateTrack(mixer);
                    m_tracks[i] = track;
                    m_track_active[i] = true;
                    
                    MIX_SetTrackAudio(m_tracks[i], audio);
                    MIX_PlayTrack(m_tracks[i], 0);
                    
                    return &m_tracks[i];
                }
            }

            return nullptr;
        }

        void Update()
        {
            for(size_t i = 0; i < MAX_TRACKS; i++)
            {
                if(!MIX_TrackPlaying(m_tracks[i]))
                {
                    MIX_DestroyTrack(m_tracks[i]);
                    m_track_active[i] = false;
                }
            }
        }

    private:
        bool m_track_active[MAX_TRACKS];
        MIX_Track* m_tracks[MAX_TRACKS];
};