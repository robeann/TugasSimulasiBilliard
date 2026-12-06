#include "SoundManager.h"
#include <cstdlib>
#include <fstream>

namespace {
    const float SOUND_OUTPUT_GAIN = 1.15f;
    const char* const FILE_NAMES[] = {
        "cue_hit.wav",
        "ball_collision.wav",
        "cushion_hit.wav",
        "pocket.wav"
    };
}

SoundManager::SoundManager()
    : buffers(static_cast<size_t>(SoundEffect::Count)),
      loaded(static_cast<size_t>(SoundEffect::Count), false),
      voices(VOICE_COUNT),
      nextVoice(0),
      muted(false)
{
}

bool SoundManager::loadEffect(SoundEffect effect, const std::string& fileName)
{
    const size_t index = static_cast<size_t>(effect);
    loaded[index] = buffers[index].loadFromFile(folder + fileName);
    return loaded[index];
}

bool SoundManager::load()
{

    const char* const candidates[] = {
        "sounds/", "bin/sounds/", "../bin/sounds/", "../sounds/"
    };

    bool found = false;
    for (size_t i = 0; i < sizeof(candidates) / sizeof(candidates[0]) && !found; ++i) {
        std::ifstream probe(std::string(candidates[i]) + FILE_NAMES[0], std::ios::binary);
        if (probe.good()) {
            folder = candidates[i];
            found = true;
        }
    }
    if (!found) return false;

    bool allLoaded = true;
    for (size_t i = 0; i < static_cast<size_t>(SoundEffect::Count); ++i)
        if (!loadEffect(static_cast<SoundEffect>(i), FILE_NAMES[i])) allLoaded = false;
    return allLoaded;
}

void SoundManager::play(SoundEffect effect, float volume, float pitch)
{
    if (muted) return;
    const size_t index = static_cast<size_t>(effect);
    if (index >= loaded.size() || !loaded[index]) return;

    if (volume < 0.f) volume = 0.f;
    if (volume > 1.f) volume = 1.f;
    if (volume < 0.02f) return;             // terlalu pelan untuk terdengar

    size_t chosen = nextVoice;
    for (size_t i = 0; i < voices.size(); ++i) {
        const size_t candidate = (nextVoice + i) % voices.size();
        if (voices[candidate].getStatus() != sf::Sound::Playing) {
            chosen = candidate;
            break;
        }
    }
    nextVoice = (chosen + 1) % voices.size();

    sf::Sound& voice = voices[chosen];
    voice.stop();
    voice.setBuffer(buffers[index]);
    const float outputVolume = volume * SOUND_OUTPUT_GAIN * 100.f;
    voice.setVolume(outputVolume > 100.f ? 100.f : outputVolume);
    voice.setPitch(pitch);
    voice.play();
}

void SoundManager::setMuted(bool value)
{
    muted = value;
    if (muted)
        for (size_t i = 0; i < voices.size(); ++i) voices[i].stop();
}

void SoundManager::toggleMute()
{
    setMuted(!muted);
}
