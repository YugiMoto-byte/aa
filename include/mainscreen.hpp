#ifndef MAINSCREEN_HPP
#define MAINSCREEN_HPP

#include "screen.hpp"
#include <functional>

class MainScreen : public Screen {
private:
    Menu *menu;
    
public:
    MainScreen();
    
    void setup(TTF_Font *font, int screenWidth, int screenHeight);
    void updateLayout(int width, int height);
    
    std::function<void()> onStartGame;
    std::function<void()> onOptions;
    std::function<void()> onQuit;
};

#endif