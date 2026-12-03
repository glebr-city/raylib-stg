//
// Created by n on 02/12/2026.
//

#ifndef RAYLIB_STG_MUSICHANDLER_H
#define RAYLIB_STG_MUSICHANDLER_H
#include <array>
#include <string>

#include "GlobalVariables.h"
#include "raylib.h"
typedef enum
{
    SONG_STAGE_1,

    SONG_COUNT
} SONGS;
class MusicHandler
{
private:
    static const std::array<std::string, SONG_COUNT> songPaths;
    static SONGS currentSong;
    static Music music;
    static bool musicLoaded;
public:
    static void StopMusic()
    {
        if (musicLoaded)
        {
            if (IsMusicStreamPlaying(music))
                StopMusicStream(music);
            UnloadMusicStream(music);
            musicLoaded = false;
        }
    }
    static void PlaySong(const SONGS _song)
    {
        if (musicLoaded)
        {
            if (IsMusicStreamPlaying(music))
            {
                if (_song == currentSong)
                    return;
                StopMusicStream(music);
            }
            UnloadMusicStream(music);
            musicLoaded = false;
        }
        currentSong = _song;
        music = LoadMusicStream(songPaths.at(_song).c_str());
        musicLoaded = true;
        PlayMusicStream(music);
        SetMusicVolume(GlobalVariables::GetMusicVolume());
    };

    static void SetPause(const bool _paused)
    {
        if (_paused)
            PauseMusicStream(music);
        else
            ResumeMusicStream(music);
    }

    static void HandleMusic()
    {
        if (musicLoaded)
            UpdateMusicStream(music);
    }


    static void SetMusicVolume(const int volume)
    {
        GlobalVariables::SetMusicVolume(volume);
        ::SetMusicVolume(music, std::clamp(static_cast<float>(volume) / 100, 0.0f, 1.0f));
    }
};
#endif //RAYLIB_STG_MUSICHANDLER_H