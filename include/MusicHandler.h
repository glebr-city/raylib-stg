//
// Created by n on 02/12/2026.
//

#ifndef RAYLIB_STG_MUSICHANDLER_H
#define RAYLIB_STG_MUSICHANDLER_H
#include <array>
#include <string>

#include "GlobalVariables.h"
#include "raylib.h"
#include "SongList.h"

class MusicHandler
{
private:
    static const std::array<std::string, SONG_COUNT> songPaths;
    static SONGS currentSong;
    static SONGS desiredSong;
    static Music music;
    static bool musicLoaded;
    static bool isFading;
    static float currentFadeMultiplier;

    static void actuallyPlaySong(const SONGS _song)
    {
        currentSong = _song;
        music = LoadMusicStream(songPaths.at(_song).c_str());
        musicLoaded = true;
        PlayMusicStream(music);
        SetMusicVolume(GlobalVariables::GetMusicVolume());
    }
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
                isFading = true;
                desiredSong = _song;
                return;
            }
            UnloadMusicStream(music);
            musicLoaded = false;
        }
        actuallyPlaySong(_song);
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
        if (isFading)
        {
            currentFadeMultiplier -= 0.01f;
            if (currentFadeMultiplier <= 0.0f)
            {
                isFading = false;
                currentFadeMultiplier = 1.0f;
                if (IsMusicStreamPlaying(music))
                    StopMusicStream(music);
                if (musicLoaded)
                {
                    musicLoaded = false;
                    UnloadMusicStream(music);
                }
                if (desiredSong == SONG_NULL)
                {
                    if (IsMusicStreamPlaying(music))
                        StopMusicStream(music);
                } else
                    actuallyPlaySong(desiredSong);
                desiredSong = SONG_NULL;
            }
            SetMusicVolume(GlobalVariables::GetMusicVolume() * currentFadeMultiplier, false);
        }
    }


    static void SetMusicVolume(const int volume, const bool changeSettings = true)
    {
        if (changeSettings)
            GlobalVariables::SetMusicVolume(volume);
        ::SetMusicVolume(music, std::clamp(static_cast<float>(volume) / 230, 0.0f, 1.0f));
    }
};
#endif //RAYLIB_STG_MUSICHANDLER_H