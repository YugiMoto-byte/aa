#include "game.hpp"
#include <iostream>
#include <stdexcept>

Game::Game() {
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
        throw std::runtime_error(std::string("SDL init failed: ") + SDL_GetError());
    }
    
    if (!TTF_Init()) {
        SDL_Quit();
        throw std::runtime_error(std::string("TTF init failed: ") + SDL_GetError());
    }
    
    SDL_DisplayID display = SDL_GetPrimaryDisplay();
    if (display == 0) {
        TTF_Quit();
        SDL_Quit();
        throw std::runtime_error(std::string("No display found: ") + SDL_GetError());
    }
    
    const SDL_DisplayMode *mode = SDL_GetDesktopDisplayMode(display);
    if (mode == nullptr) {
        TTF_Quit();
        SDL_Quit();
        throw std::runtime_error(std::string("Failed to get display mode: ") + SDL_GetError());
    }
    
    screenWidth = mode->w;
    screenHeight = mode->h;
    
    window = SDL_CreateWindow("Game", screenWidth, screenHeight, SDL_WINDOW_FULLSCREEN);
    if (window == nullptr) {
        TTF_Quit();
        SDL_Quit();
        throw std::runtime_error(std::string("Failed to create window: ") + SDL_GetError());
    }
    
    renderer = SDL_CreateRenderer(window, NULL);
    if (renderer == nullptr) {
        SDL_DestroyWindow(window);
        TTF_Quit();
        SDL_Quit();
        throw std::runtime_error(std::string("Failed to create renderer: ") + SDL_GetError());
    }
    
    font = TTF_OpenFont("assets/font.ttf", 24);
    if (!font) {
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        TTF_Quit();
        SDL_Quit();
        throw std::runtime_error("Failed to load font");
    }
    
    // Setup main screen
    mainScreen.setup(font, screenWidth, screenHeight);
    mainScreen.onStartGame = [this]() {
        state = GameState::Playing;
        currentScreen = &gameScreen;
        gameScreen.reset();
    };
    mainScreen.onOptions = [this]() {
        state = GameState::Options;
        currentScreen = &optionsScreen;
        optionsScreen.cameFromGame = false;
    };
    mainScreen.onQuit = [this]() {
        running = false;
    };
    
    // Setup options screen
    optionsScreen.setup(font, screenWidth, screenHeight, &audio, window);
    optionsScreen.onBack = [this]() {
        state = GameState::MainMenu;
        currentScreen = &mainScreen;
        updateScreenSize();
    };
    optionsScreen.onBackToGame = [this]() {
        state = GameState::Playing;
        currentScreen = &gameScreen;
        optionsScreen.cameFromGame = false;
    };
    
    // Setup game screen
    gameScreen.setup(screenWidth, screenHeight, font);
    gameScreen.onOptions = [this]() {
        state = GameState::Options;
        currentScreen = &optionsScreen;
        optionsScreen.cameFromGame = true;
    };
    gameScreen.onQuitToMenu = [this]() {
        state = GameState::MainMenu;
        currentScreen = &mainScreen;
    };
    
    // Load and play audio
    if (audio.loadWAV("assets/the-return-of-the-8-bit-era-301292.wav")) {
        audio.setVolume(0.5f);
        audio.setLooping(true);
        audio.play();
    }
    
    currentScreen = &mainScreen;
    lastFrameTime = SDL_GetTicks();
}

Game::~Game() {
    mainScreen.cleanup();
    optionsScreen.cleanup();
    gameScreen.cleanup();
    audio.cleanup();
    if (font) {
        TTF_CloseFont(font);
    }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    SDL_Quit();
}

void Game::updateScreenSize() {
    int w, h;
    SDL_GetWindowSize(window, &w, &h);
    screenWidth = w;
    screenHeight = h;
    mainScreen.updateLayout(w, h);
}

void Game::handleEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            running = false;
            continue;
        }
        
        if (event.type == SDL_EVENT_WINDOW_RESIZED) {
            screenWidth = event.window.data1;
            screenHeight = event.window.data2;
            mainScreen.updateLayout(screenWidth, screenHeight);
            gameScreen.setup(screenWidth, screenHeight, font);
        }
        
        currentScreen->handleEvent(event);
    }
}

void Game::update() {
    Uint64 currentTime = SDL_GetTicks();
    deltaTime = (currentTime - lastFrameTime) / 1000.0f;
    lastFrameTime = currentTime;
    
    if (deltaTime > 0.1f) {
        deltaTime = 0.1f;
    }
    
    audio.update();
    
    if (state == GameState::Playing) {
        gameScreen.update(deltaTime);
    }
}

void Game::render() {
    SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
    SDL_RenderClear(renderer);
    
    currentScreen->render(renderer);
    
    SDL_RenderPresent(renderer);
}

void Game::run() {
    while (running) {
        handleEvents();
        update();
        render();
    }
}