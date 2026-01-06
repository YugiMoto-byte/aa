#ifndef AUDIO_HPP
#define AUDIO_HPP

#include <SDL3/SDL.h>
#include <string>

class Audio {
private:
    SDL_AudioStream *stream = nullptr;
    SDL_AudioSpec spec;
    Uint8 *audioData = nullptr;
    Uint32 audioLength = 0;
    float volume = 1.0f;
    bool playing = false;
    bool looping = true;
    
public:
    Audio();
    ~Audio();
    bool loadWAV(const std::string &path);
    void play();
    void stop();
    void update();  // Call this every frame to handle looping
    void setVolume(float vol);
    float getVolume();
    void setLooping(bool loop);
    void cleanup();
};

#endif