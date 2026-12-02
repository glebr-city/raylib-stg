//
// Created by n on 12/08/2026.
//

//Code written by Jeffery Myers. Thank you! <3
#ifndef RAYLIB_STG_SOUNDDATA_H
#define RAYLIB_STG_SOUNDDATA_H
#include <stdexcept>
#include <vector>

#include "raylib.h"
#include "RNGHandler.h"

class SoundData
{
private:
    Sound MasterSound = {};
    std::vector<Sound> Instances = std::vector<Sound>();
    Sound loopingInstance{};
    std::string_view DEBUG_name = {};
    bool shouldLoop = false;
public:

    SoundData(const std::string_view name)
    {
        MasterSound = LoadSound(name.data());
        loopingInstance = LoadSoundAlias(MasterSound);
        DEBUG_name = name;
    }

    ~SoundData()
    {
        for (const Sound& sound : Instances)
        {
            UnloadSoundAlias(sound);
        }
        UnloadSoundAlias(loopingInstance);
        UnloadSound(MasterSound);
    }

    void Pause() const
    {
        PauseSound(MasterSound);
        for (const Sound& sound : Instances)
            PauseSound(sound);
        PauseSound(loopingInstance);
    }

    void Resume() const
    {
        ResumeSound(MasterSound);
        for (const Sound& sound : Instances)
            ResumeSound(sound);
        ResumeSound(loopingInstance);
    }


    [[nodiscard]] bool IsPlaying() const
    {
        if (IsSoundPlaying(MasterSound))
            return true;
        for (const auto & Instance : Instances)
        {
            if (IsSoundPlaying(Instance))
            {
                return true;
            }
        }
        return false;
    }

    bool IsPlaying(const size_t _index, const bool loop = false)
    {
        if (loop)
            return IsSoundPlaying(loopingInstance);
        if (_index == 0)
        {
            return IsSoundPlaying(MasterSound);
        }
        if (_index >= Instances.size())
            return false;
        return IsSoundPlaying(GetSoundInstance(_index));
    }
    size_t Play(const bool loop = false, const bool constantPitch = false)
    {
        if (loop)
        {
            shouldLoop = true;
            PlaySound(loopingInstance);
            return 0;
        }
        if (!IsSoundPlaying(MasterSound))
        {
            PlaySound(MasterSound);
            if (!constantPitch)
                SetSoundPitch(MasterSound, 0.95f + static_cast<float>(RNGHandler::GetSeed() % 2000) / 40000);
            else
                SetSoundPitch(MasterSound, 1);
            return 0;
        }
        for (size_t i = 0; i < Instances.size(); ++i)
        {
            if (!IsSoundPlaying(Instances[i]))
            {
                PlaySound(Instances[i]);
                if (!constantPitch)
                    SetSoundPitch(Instances[i], 0.95f + static_cast<float>(RNGHandler::GetSeed() % 2000) / 40000);
                else
                    SetSoundPitch(Instances[i], 1);
                return i+1;
            }
        }

        Instances.emplace_back(LoadSoundAlias(MasterSound));
        PlaySound(Instances.back());
        return Instances.size();
    }

    size_t Play(const size_t index, const bool loop = false)
    {
        if (loop)
        {
            shouldLoop = true;
            PlaySound(loopingInstance);
            return 0;
        }
        if (index >= Instances.size())
            return Play();
        if (!IsPlaying(index))
            PlaySound(GetSoundInstance(index));
        return index;
    }

    Sound& GetSoundInstance(const size_t instance, const bool loop = false)
    {
        if (loop)
            return loopingInstance;
        if (instance == 0)
            return MasterSound;
        else if (instance <= Instances.size())
            return Instances[instance - 1];
        else
            throw std::out_of_range("Sound instance index out of range");
    }

    void StopAllSounds()
    {
        StopSound(MasterSound);
        shouldLoop = false;
        StopSound(loopingInstance);
        for (const Sound& sound : Instances)
            StopSound(sound);
    }

    void SetVolume(const float volume, const size_t instance, const bool loop = false)
    {
        if (loop)
            SetSoundVolume(loopingInstance, volume);
        else
            SetSoundVolume(GetSoundInstance(instance), volume);
    }

    void Stop(const size_t index, const bool loop = false)
    {
        if (loop)
        {
            shouldLoop = false;
            StopSound(loopingInstance);
        }
        else if (index < Instances.size())
        {
            StopSound(GetSoundInstance(index));
        }
    }
    [[nodiscard]] bool GetShouldLoop() const
    {
        return shouldLoop;
    }
};
#endif //RAYLIB_STG_SOUNDDATA_H