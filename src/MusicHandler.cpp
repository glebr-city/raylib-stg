#include "MusicHandler.h"

#include <array>
//
// Created by n on 02/12/2026.
//

const std::array<std::string, SONG_COUNT> MusicHandler::songPaths{
    "./resources/music/Cyberjunk.mp3",
};

Music MusicHandler::music{};
bool MusicHandler::musicLoaded = false;
SONGS MusicHandler::currentSong{};