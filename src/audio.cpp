#include "audio.hpp"
#include <iostream>
#include <algorithm>

Audio::Audio() {}

Audio::~Audio() {}

bool Audio::loadWAV(const std::string &path) {
    std::cout << "Loading WAV: " << path << std::endl;
    
    if (!SDL_LoadWAV(path.c_str(), &spec, &audioData, &audioLength)) {
        std::cerr << "Failed to load WAV: " << SDL_GetError() << std::endl;
        return false;
    }
    
    std::cout << "WAV loaded successfully" << std::endl;
    std::cout << "  Length: " << audioLength << " bytes" << std::endl;
    std::cout << "  Format: " << spec.format << std::endl;
    std::cout << "  Channels: " << (int)spec.channels << std::endl;
    std::cout << "  Frequency: " << spec.freq << " Hz" << std::endl;
    
    stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, NULL, NULL);
    if (!stream) {
        std::cerr << "Failed to open audio device: " << SDL_GetError() << std::endl;
        return false;
    }
    
    std::cout << "Audio device opened successfully" << std::endl;
    
    return true;
}

void Audio::play() {
    if (stream && audioData) {
        // Clear any existing data
        SDL_ClearAudioStream(stream);
        
        // Put fresh audio data
        if (!SDL_PutAudioStreamData(stream, audioData, audioLength)) {
            std::cerr << "Failed to put audio data: " << SDL_GetError() << std::endl;
            return;
        }
        
        // Set volume
        SDL_SetAudioStreamGain(stream, volume);
        
        // Start playing
        SDL_ResumeAudioStreamDevice(stream);
        playing = true;
        
        std::cout << "Audio playing" << std::endl;
    } else {
        std::cerr << "Cannot play: stream=" << stream << " audioData=" << (void*)audioData << std::endl;
    }
}

void Audio::stop() {
    if (stream) {
        SDL_PauseAudioStreamDevice(stream);
        playing = false;
    }
}

void Audio::update() {
    if (!playing || !looping || !stream || !audioData) return;
    
    // Check how much data is queued
    int queued = SDL_GetAudioStreamQueued(stream);
    
    // If running low, add more data for looping
    if (queued < (int)audioLength / 2) {
        SDL_PutAudioStreamData(stream, audioData, audioLength);
    }
}

void Audio::setVolume(float vol) {
    volume = std::clamp(vol, 0.0f, 1.0f);
    if (stream) {
        SDL_SetAudioStreamGain(stream, volume);
    }
}

float Audio::getVolume() {
    return volume;
}

void Audio::setLooping(bool loop) {
    looping = loop;
}

void Audio::cleanup() {
    if (stream) {
        SDL_DestroyAudioStream(stream);
        stream = nullptr;
    }
    if (audioData) {
        SDL_free(audioData);
        audioData = nullptr;
    }
}