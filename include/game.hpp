#ifndef GAME_HPP
#define GAME_HPP

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "mainscreen.hpp"
#include "optionsscreen.hpp"
#include "gamescreen.hpp"
#include "audio.hpp"

enum class GameState {
    MainMenu,
    Options,
    Playing
};

class Game {
private:
    SDL_Window *window;
    SDL_Renderer *renderer;
    
    MainScreen mainScreen;
    OptionsScreen optionsScreen;
    GameScreen gameScreen;
    Screen *currentScreen;
    
    Audio audio;
    bool running = true;
    int screenWidth;
    int screenHeight;
    GameState state = GameState::MainMenu;
    TTF_Font *font = nullptr;
    
    Uint64 lastFrameTime = 0;
    float deltaTime = 0;
    
    void updateScreenSize();
    
public:
    Game();
    ~Game();
    void handleEvents();
    void update();
    void render();
    void run();
};

#endif