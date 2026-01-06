#include "optionsscreen.hpp"
#include <iostream>

OptionsScreen::OptionsScreen() 
    : menu(nullptr), volumeSlider(nullptr), windowRef(nullptr), fontRef(nullptr) {
    resolutions = {
        {1280, 720},
        {1366, 768},
        {1600, 900},
        {1920, 1080},
        {2560, 1440}
    };
}

void OptionsScreen::updateLayout(int width, int height) {
    if (!menu || !volumeSlider) return;
    
    float menuY = height / 2.0f - 150;
    menu->setPosition(
        (width - menu->itemWidth) / 2.0f,
        menuY
    );
    
    volumeSlider->setPosition(
        (width - volumeSlider->width) / 2.0f,
        menuY + (menu->items.size() * menu->itemSpacing) + 50
    );
}

void OptionsScreen::setup(TTF_Font *font, int screenWidth, int screenHeight, Audio *audio, SDL_Window *window) {
    windowRef = window;
    fontRef = font;
    fullscreenWidth = screenWidth;
    fullscreenHeight = screenHeight;
    
    // Find closest resolution to current screen
    for (size_t i = 0; i < resolutions.size(); i++) {
        if (resolutions[i].width <= screenWidth && resolutions[i].height <= screenHeight) {
            currentResolutionIndex = i;
        }
    }
    
    // Create menu
    menu = addMenu({
        "Display: Fullscreen",
        "Resolution: " + resolutions[currentResolutionIndex].toString(),
        "Back"
    });
    menu->setFont(font);
    
    Menu *menuPtr = menu;
    menu->onSelect = [this, menuPtr](int index, const std::string &item) {
        if (index == 0) {
            if (displayMode == DisplayMode::Fullscreen) {
                setDisplayMode(DisplayMode::Windowed);
                menuPtr->items[0] = "Display: Windowed";
            } else {
                setDisplayMode(DisplayMode::Fullscreen);
                menuPtr->items[0] = "Display: Fullscreen";
            }
        } else if (index == 1) {
            cycleResolution();
        } else if (item == "Back") {
            if (onBack) onBack();
        }
    };
    
    // Create volume slider
    volumeSlider = addSlider("Volume", 0.5f);
    volumeSlider->setFont(font);
    
    if (audio) {
        volumeSlider->onChange = [audio](float value) {
            audio->setVolume(value);
        };
    }
    
    // Initial layout
    updateLayout(screenWidth, screenHeight);
}

void OptionsScreen::setDisplayMode(DisplayMode mode) {
    if (!windowRef) return;
    
    displayMode = mode;
    
    if (mode == DisplayMode::Fullscreen) {
        SDL_SetWindowFullscreen(windowRef, true);
        updateLayout(fullscreenWidth, fullscreenHeight);
    } else {
        SDL_SetWindowFullscreen(windowRef, false);
        Resolution res = resolutions[currentResolutionIndex];
        SDL_SetWindowSize(windowRef, res.width, res.height);
        SDL_SetWindowPosition(windowRef, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
        updateLayout(res.width, res.height);
    }
}

void OptionsScreen::cycleResolution() {
    if (!menu) return;
    
    currentResolutionIndex = (currentResolutionIndex + 1) % resolutions.size();
    Resolution res = resolutions[currentResolutionIndex];
    
    menu->items[1] = "Resolution: " + res.toString();
    
    if (displayMode == DisplayMode::Windowed && windowRef) {
        SDL_SetWindowSize(windowRef, res.width, res.height);
        SDL_SetWindowPosition(windowRef, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
        updateLayout(res.width, res.height);
    }
}