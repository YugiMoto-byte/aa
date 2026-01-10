#include "optionsscreen.hpp"
#include <iostream>
#include <algorithm>

OptionsScreen::OptionsScreen() {}

void OptionsScreen::detectResolutions(int maxWidth, int maxHeight) {
    resolutions.clear();
    
    std::vector<Resolution> commonResolutions = {
        {640, 480},
        {800, 600},
        {1024, 768},
        {1280, 720},
        {1280, 800},
        {1366, 768},
        {1440, 900},
        {1600, 900},
        {1680, 1050},
        {1920, 1080},
        {2560, 1440},
        {3840, 2160}
    };
    
    for (const auto &res : commonResolutions) {
        if (res.width <= maxWidth && res.height <= maxHeight) {
            resolutions.push_back(res);
        }
    }
    
    Resolution native = {maxWidth, maxHeight};
    bool hasNative = false;
    for (const auto &res : resolutions) {
        if (res == native) {
            hasNative = true;
            break;
        }
    }
    if (!hasNative) {
        resolutions.push_back(native);
    }
    
    std::sort(resolutions.begin(), resolutions.end(), [](const Resolution &a, const Resolution &b) {
        return a.width < b.width || (a.width == b.width && a.height < b.height);
    });
    
    currentResolutionIndex = resolutions.size() - 1;
}

std::vector<std::string> OptionsScreen::getResolutionStrings() {
    std::vector<std::string> strings;
    for (const auto &res : resolutions) {
        strings.push_back(res.toString());
    }
    return strings;
}

void OptionsScreen::updateLayout(int width, int height) {
    if (!displayMenu || !backMenu || !volumeSlider || !resolutionDropdown) return;
    
    // Set screen height for dropdown scrolling
    resolutionDropdown->setScreenHeight(height);
    
    displayMenu->recalculateWidth();
    backMenu->recalculateWidth();
    resolutionDropdown->recalculateWidth();
    
    float elementSpacing = 50;
    float displayMenuHeight = displayMenu->items.size() * displayMenu->itemSpacing;
    float dropdownHeight = resolutionDropdown->height;
    float sliderHeight = volumeSlider->barHeight;
    float backHeight = backMenu->itemHeight;
    
    float totalHeight = displayMenuHeight + elementSpacing;
    if (displayMode == DisplayMode::Windowed) {
        totalHeight += dropdownHeight + elementSpacing;
    }
    totalHeight += sliderHeight + elementSpacing + backHeight;
    
    float startY = (height - totalHeight) / 2.0f;
    float currentY = startY;
    
    // Display menu
    displayMenu->setPosition(
        (width - displayMenu->itemWidth) / 2.0f,
        currentY
    );
    currentY += displayMenuHeight + elementSpacing;
    
    // Resolution dropdown (only in windowed mode)
    if (displayMode == DisplayMode::Windowed) {
        resolutionDropdown->setPosition(
            (width - resolutionDropdown->getTotalWidth()) / 2.0f,
            currentY
        );
        currentY += dropdownHeight + elementSpacing;
    }
    
    // Volume slider
    volumeSlider->setPosition(
        (width - volumeSlider->getTotalWidth()) / 2.0f,
        currentY
    );
    currentY += sliderHeight + elementSpacing;
    
    // Back button
    backMenu->setPosition(
        (width - backMenu->itemWidth) / 2.0f,
        currentY
    );
}

void OptionsScreen::setup(TTF_Font *font, int screenWidth, int screenHeight, Audio *audio, SDL_Window *window) {
    if (!font || !window) {
        std::cerr << "OptionsScreen::setup - invalid parameters" << std::endl;
        return;
    }
    
    windowRef = window;
    fontRef = font;
    fullscreenWidth = screenWidth;
    fullscreenHeight = screenHeight;
    
    detectResolutions(screenWidth, screenHeight);
    
    // Display mode menu
    displayMenu = addMenu({"Display: Fullscreen"});
    displayMenu->setFont(font);
    
    displayMenu->onSelect = [this](int index, const std::string &item) {
        if (displayMode == DisplayMode::Fullscreen) {
            displayMode = DisplayMode::Windowed;
            displayMenu->items[0] = "Display: Windowed";
            setDisplayMode(DisplayMode::Windowed);
        } else {
            displayMode = DisplayMode::Fullscreen;
            displayMenu->items[0] = "Display: Fullscreen";
            setDisplayMode(DisplayMode::Fullscreen);
        }
        displayMenu->recalculateWidth();
        
        if (displayMode == DisplayMode::Fullscreen) {
            updateLayout(fullscreenWidth, fullscreenHeight);
        } else {
            Resolution res = resolutions[currentResolutionIndex];
            updateLayout(res.width, res.height);
        }
    };
    
    // Resolution dropdown
    resolutionDropdown = addDropdown("Resolution:", getResolutionStrings());
    resolutionDropdown->setFont(font);
    resolutionDropdown->setSelectedIndex(currentResolutionIndex);
    
    resolutionDropdown->onChange = [this](int index, const std::string &option) {
        applyResolution(index);
    };
    
    // Volume slider
    volumeSlider = addSlider("Volume:", 0.5f);
    volumeSlider->setFont(font);
    
    if (audio) {
        volumeSlider->onChange = [audio](float value) {
            audio->setVolume(value);
        };
    }
    
    // Back menu
    backMenu = addMenu({"Back"});
    backMenu->setFont(font);
    
    backMenu->onSelect = [this](int index, const std::string &item) {
        if (onBack) {
            onBack();
        }
    };
    
    updateLayout(screenWidth, screenHeight);
}

void OptionsScreen::setDisplayMode(DisplayMode mode) {
    if (!windowRef) return;
    
    if (mode == DisplayMode::Fullscreen) {
        SDL_SetWindowFullscreen(windowRef, true);
    } else {
        SDL_SetWindowFullscreen(windowRef, false);
        Resolution res = resolutions[currentResolutionIndex];
        SDL_SetWindowSize(windowRef, res.width, res.height);
        SDL_SetWindowPosition(windowRef, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    }
}

void OptionsScreen::applyResolution(int index) {
    if (index < 0 || index >= static_cast<int>(resolutions.size())) return;
    
    currentResolutionIndex = index;
    Resolution res = resolutions[currentResolutionIndex];
    
    if (displayMode == DisplayMode::Windowed && windowRef) {
        SDL_SetWindowSize(windowRef, res.width, res.height);
        SDL_SetWindowPosition(windowRef, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
        updateLayout(res.width, res.height);
    }
}

void OptionsScreen::render(SDL_Renderer *renderer) {
    if (!renderer) return;
    
    // Render display menu
    if (displayMenu) {
        displayMenu->render(renderer);
    }
    
    // Render dropdown base only in windowed mode
    if (displayMode == DisplayMode::Windowed && resolutionDropdown) {
        resolutionDropdown->renderBase(renderer);
    }
    
    // Render volume slider
    if (volumeSlider) {
        volumeSlider->render(renderer);
    }
    
    // Render back menu
    if (backMenu) {
        backMenu->render(renderer);
    }
    
    // Render dropdown list LAST so it appears on top
    if (displayMode == DisplayMode::Windowed && resolutionDropdown) {
        resolutionDropdown->renderList(renderer);
    }
}