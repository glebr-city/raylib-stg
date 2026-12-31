//
// Created by n on 02/08/2026.
//
#include "SoundHandler.h"

#include <iostream>
#include <vector>

#include "GlobalVariables.h"
#include "SoundData.h"
float SoundHandler::soundVolume = 1;

std::vector<SoundData> SoundHandler::sounds = {};




void SoundHandler::SetAllSoundPause(const bool p)
{
    if (p)
    {
        for (const SoundData& sound : sounds)
            {
                sound.Pause();
            }
    } else
    {
            for (const SoundData& sound : sounds)
            {
                sound.Resume();
            }
    }
}
size_t SoundHandler::PlaySound(const SOUNDS i, const bool loop)
{
    return sounds.at(static_cast<size_t>(i)).Play(loop);
}


size_t SoundHandler::PlaySound(const size_t index, const SOUNDS i, const bool loop)
{

    return sounds.at(static_cast<size_t>(i)).Play(index, loop);
    /*
    if (index < MAX_OVERLAP)
    {
        if (loop && ::IsSoundPlaying(currentSounds[i][index]))
            return index;
        (currentSounds[i][index].);
        return index;
    }
    std::array<uint, MAX_OVERLAP> frameCounts{};
    for (unsigned char j = 0; j < MAX_OVERLAP; j++) //See if any Sounds are free.
    {
        if (!::IsSoundPlaying(currentSounds[i][j]))
        {
            ::PlaySound(currentSounds[i][j]);
            return j;
        }
        frameCounts[j] = currentSounds[i][j].frameCount;
    }
    unsigned short int largestFrameCount = 0;
    unsigned char largestIndex = 0;
    for (unsigned char _frameCount = 0; _frameCount < MAX_OVERLAP; _frameCount++) //No sounds are free; find the one farthest into its playback, and restart it.
    {
        if (frameCounts[_frameCount] > largestFrameCount)
        {
            largestFrameCount = frameCounts[_frameCount];
            largestIndex = _frameCount;
        }
    }
    ::PlaySound(currentSounds[i][largestIndex]);
    return 0;
    */
}

SOUNDS SoundHandler::PlayAnySound(const std::vector<SOUNDS>& i, bool loop, unsigned char index)
{
    if (index < SOUND_MAX_OVERLAP)
    {
        for (const SOUNDS _sound : i)
        {
            if (!IsSoundPlaying(_sound, index, {}))
            {
                PlaySound(index, _sound, loop);
                return _sound;
            }
        }
        PlaySound(index, i[0], loop);
        return i[0];
    }
    for (const SOUNDS _sound : i)
    {
        if (!IsSoundPlaying(_sound))
        {
            PlaySound(_sound, loop);
            return _sound;
        }
    }
    PlaySound(i[0], loop);
    return i[0];

}


void SoundHandler::StopSound(const SOUNDS i)
{
    sounds.at(static_cast<size_t>(i)).StopAllSounds();
}

void SoundHandler::StopSound(const SOUNDS i, const size_t index, const bool loop)
{
    sounds.at(static_cast<size_t>(i)).Stop(index, loop);
    /*if (index < MAX_OVERLAP)
    {
        ::StopSound(currentSounds[i][index]);
        return;
    }
    for (const Sound j : currentSounds[i])
        ::StopSound(j);*/
}


void SoundHandler::StopAllSounds()
{
    for (auto& sd : sounds) //Should this be using the SOUNDS enum, somehow?
    {
        sd.StopAllSounds();
    }
}

bool SoundHandler::IsSoundPlaying(const SOUNDS i)
{
    return sounds.at(static_cast<size_t>(i)).IsPlaying();
    /*
    if (index < MAX_OVERLAP)
        return ::IsSoundPlaying(currentSounds[i][index]);

    for (const Sound j : currentSounds[i])
    {
        if (::IsSoundPlaying(j))
            return true;
    }
    return false;
    */
}

bool SoundHandler::IsSoundPlaying(const SOUNDS i, const size_t index, const bool loop = false)
{
    return sounds.at(static_cast<size_t>(i)).IsPlaying(index, loop);
    /*
    if (index < MAX_OVERLAP)
        return ::IsSoundPlaying(currentSounds[i][index]);

    for (const Sound j : currentSounds[i])
    {
        if (::IsSoundPlaying(j))
            return true;
    }
    return false;
    */
}

void SoundHandler::HandleLoopingSounds()
{
    for (auto& soundData : sounds)
    {
        if (soundData.GetShouldLoop() && !soundData.IsPlaying(0, true))
            soundData.Play(true, true);
    }
}

