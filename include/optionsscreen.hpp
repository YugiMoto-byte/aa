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
    bool operator==(const Resolution &other) const {
        return width == other.width && height == other.height;
    }
};

class OptionsScreen : public Screen {
private:
    Menu *displayMenu = nullptr;
    Menu *backMenu = nullptr;
    Slider *volumeSlider = nullptr;
    Dropdown *resolutionDropdown = nullptr;
    DisplayMode displayMode = DisplayMode::Fullscreen;
    SDL_Window *windowRef = nullptr;
    TTF_Font *fontRef = nullptr;
    
    std::vector<Resolution> resolutions;
    int currentResolutionIndex = 0;
    
    int fullscreenWidth = 0;
    int fullscreenHeight = 0;
    
    void detectResolutions(int maxWidth, int maxHeight);
    std::vector<std::string> getResolutionStrings();
    
public:
    OptionsScreen();
    
    void setup(TTF_Font *font, int screenWidth, int screenHeight, Audio *audio, SDL_Window *window);
    void updateLayout(int width, int height);
    void setDisplayMode(DisplayMode mode);
    void applyResolution(int index);
    void render(SDL_Renderer *renderer) override;
    bool handleEvent(SDL_Event &event) override;
    
    bool cameFromGame = false;
    std::function<void()> onBack;
    std::function<void()> onBackToGame;
};

#endif