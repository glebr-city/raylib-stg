#include "MusicHandler.h"

#include <array>
//
// Created by n on 02/12/2026.
//

const std::array<std::string, SONG_COUNT> MusicHandler::songPaths{
    "",
};

Music MusicHandler::music{};
bool MusicHandler::musicLoaded = false;
SONGS MusicHandler::currentSong{};