#include "mainscreen.hpp"

MainScreen::MainScreen() {}

void MainScreen::setup(TTF_Font *font, int screenWidth, int screenHeight) {
    menu = addMenu({"Start Game", "Options", "Quit"});
    menu->setFont(font);
    
    updateLayout(screenWidth, screenHeight);
    
    menu->onSelect = [this](int index, const std::string &item) {
        if (item == "Start Game" && onStartGame) {
            onStartGame();
        } else if (item == "Options" && onOptions) {
            onOptions();
        } else if (item == "Quit" && onQuit) {
            onQuit();
        }
    };
}

void MainScreen::updateLayout(int width, int height) {
    if (!menu) return;
    
    menu->recalculateWidth();
    
    menu->setPosition(
        (width - menu->itemWidth) / 2.0f,
        (height - (menu->items.size() * menu->itemSpacing)) / 2.0f
    );
}

bool MainScreen::handleEvent(SDL_Event &event) {
    if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE) {
        if (onQuit) onQuit();
        return true;
    }
    
    return Screen::handleEvent(event);
}