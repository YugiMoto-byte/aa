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
        std::cout << "Starting game..." << std::endl;
    };
    mainScreen.onOptions = [this]() {
        state = GameState::Options;
        currentScreen = &optionsScreen;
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
    
    // Load and play audio
    if (audio.loadWAV("assets/the-return-of-the-8-bit-era-301292.wav")) {
        audio.setVolume(0.5f);
        audio.setLooping(true);
        audio.play();
    }
    
    currentScreen = &mainScreen;
}

Game::~Game() {
    mainScreen.cleanup();
    optionsScreen.cleanup();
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
    mainScreen.updateLayout(w, h);
}

void Game::handleEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            running = false;
        }
        
        if (event.type == SDL_EVENT_WINDOW_RESIZED) {
            int w = event.window.data1;
            int h = event.window.data2;
            mainScreen.updateLayout(w, h);
        }
        
        if (event.type == SDL_EVENT_KEY_DOWN) {
            Menu *menu = currentScreen->getActiveMenu();
            switch (event.key.key) {
                case SDLK_ESCAPE:
                    if (state == GameState::Options) {
                        state = GameState::MainMenu;
                        currentScreen = &mainScreen;
                        updateScreenSize();
                    } else {
                        running = false;
                    }
                    break;
                case SDLK_UP:
                    if (menu) {
                        if (menu->selected == 0 || menu->selected == -1) {
                            currentScreen->prevMenu();
                        } else {
                            menu->moveUp();
                        }
                    }
                    break;
                case SDLK_DOWN:
                    if (menu) {
                        if (menu->selected == static_cast<int>(menu->items.size()) - 1) {
                            currentScreen->nextMenu();
                        } else {
                            menu->moveDown();
                        }
                    }
                    break;
                case SDLK_RETURN:
                    if (menu) menu->triggerSelection();
                    break;
            }
        }
        
        if (event.type == SDL_EVENT_MOUSE_MOTION) {
            currentScreen->handleMouseMove(event.motion.x, event.motion.y);
        }
        
        if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
            if (event.button.button == SDL_BUTTON_LEFT) {
                currentScreen->handleMouseDown(event.button.x, event.button.y);
            }
        }
        
        if (event.type == SDL_EVENT_MOUSE_BUTTON_UP) {
            if (event.button.button == SDL_BUTTON_LEFT) {
                currentScreen->handleMouseUp(event.button.x, event.button.y);
            }
        }
        
        if (event.type == SDL_EVENT_MOUSE_WHEEL) {
            currentScreen->handleMouseWheel(event.wheel.y);
        }
    }
}

void Game::update() {
    audio.update();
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