#ifndef GAMESCREEN_HPP
#define GAMESCREEN_HPP

#include "screen.hpp"
#include "player.hpp"
#include <functional>

class GameScreen : public Screen {
private:
    Player player;
    int worldWidth = 2000;
    int worldHeight = 2000;
    int screenWidth = 0;
    int screenHeight = 0;
    
    float cameraX = 0;
    float cameraY = 0;
    
    bool paused = false;
    bool initialized = false;
    Menu *pauseMenu = nullptr;
    TTF_Font *fontRef = nullptr;
    
    void updateCamera();
    void updatePauseMenuLayout();
    
public:
    GameScreen();
    
    void setup(int screenW, int screenH, TTF_Font *font);
    void reset();
    void update(float deltaTime);
    void render(SDL_Renderer *renderer) override;
    bool handleEvent(SDL_Event &event) override;
    
    bool isPaused() const { return paused; }
    
    std::function<void()> onOptions;
    std::function<void()> onQuitToMenu;
};

#endif