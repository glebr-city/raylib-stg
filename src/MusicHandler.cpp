#include "MusicHandler.h"

#include <array>
//
// Created by n on 02/12/2026.
//

const std::array<std::string, SONG_COUNT> MusicHandler::songPaths{
    "",
    "./resources/music/spaceshipShooter.ogg",
    "./resources/music/bossBattle.ogg",
    "./resources/music/megaBotBay.ogg",
    "./resources/music/battleEncounter.ogg",
    "./resources/music/warpedCaves.ogg",
    "./resources/music/spaceRay.ogg",
    "./resources/music/bleepmusic1.mp3",
};

Music MusicHandler::music{};
bool MusicHandler::musicLoaded = false;
SONGS MusicHandler::currentSong = SONG_NULL;
SONGS MusicHandler::desiredSong = SONG_NULL;
bool MusicHandler::isFading = false;
float MusicHandler::currentFadeMultiplier = 1.0f;