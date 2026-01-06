#ifndef OPTIONSSCREEN_HPP
#define OPTIONSSCREEN_HPP

#include "screen.hpp"
#include "audio.hpp"
#include <functional>
#include <vector>

enum class DisplayMode {
    Fullscreen,
    Windowed
};

struct Resolution {
    int width;
    int height;
    std::string toString() const {
        return std::to_string(width) + "x" + std::to_string(height);
    }
};

class OptionsScreen : public Screen {
private:
    Menu *menu;
    Slider *volumeSlider;
    DisplayMode displayMode = DisplayMode::Fullscreen;
    SDL_Window *windowRef;
    TTF_Font *fontRef;
    
    std::vector<Resolution> resolutions;
    int currentResolutionIndex = 0;
    
    int fullscreenWidth;
    int fullscreenHeight;
    
    void updateLayout(int width, int height);
    
public:
    OptionsScreen();
    
    void setup(TTF_Font *font, int screenWidth, int screenHeight, Audio *audio, SDL_Window *window);
    void setDisplayMode(DisplayMode mode);
    void cycleResolution();
    
    std::function<void()> onBack;
};

#endif