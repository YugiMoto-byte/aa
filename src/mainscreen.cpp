#include "mainscreen.hpp"
#include <iostream>

MainScreen::MainScreen() : menu(nullptr) {}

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