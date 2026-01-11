#include "gamescreen.hpp"
#include <algorithm>
#include <iostream>

GameScreen::GameScreen() {}

void GameScreen::setup(int screenW, int screenH, TTF_Font *font) {
    screenWidth = screenW;
    screenHeight = screenH;
    fontRef = font;
    
    // Only create pause menu once
    if (!pauseMenu && font) {
        pauseMenu = addMenu({"Resume", "Options", "Quit to Menu"});
        pauseMenu->setFont(font);
        
        pauseMenu->onSelect = [this](int index, const std::string &item) {
            if (item == "Resume") {
                paused = false;
            } else if (item == "Options") {
                if (onOptions) onOptions();
            } else if (item == "Quit to Menu") {
                paused = false;
                if (onQuitToMenu) onQuitToMenu();
            }
        };
    }
    
    updatePauseMenuLayout();
    
    // Only initialize player position once
    if (!initialized) {
        reset();
        initialized = true;
    }
    
    updateCamera();
}

void GameScreen::reset() {
    player.setPosition(
        worldWidth / 2.0f - player.width / 2.0f,
        worldHeight / 2.0f - player.height / 2.0f
    );
    player.movingUp = false;
    player.movingDown = false;
    player.movingLeft = false;
    player.movingRight = false;
    paused = false;
}

void GameScreen::updatePauseMenuLayout() {
    if (!pauseMenu) return;
    
    pauseMenu->recalculateWidth();
    pauseMenu->setPosition(
        (screenWidth - pauseMenu->itemWidth) / 2.0f,
        (screenHeight - (pauseMenu->items.size() * pauseMenu->itemSpacing)) / 2.0f
    );
}

void GameScreen::updateCamera() {
    cameraX = player.getCenterX() - screenWidth / 2.0f;
    cameraY = player.getCenterY() - screenHeight / 2.0f;
    
    // Clamp camera to world bounds
    if (screenWidth < worldWidth) {
        cameraX = std::max(0.0f, std::min(cameraX, static_cast<float>(worldWidth - screenWidth)));
    } else {
        cameraX = -(screenWidth - worldWidth) / 2.0f;
    }
    
    if (screenHeight < worldHeight) {
        cameraY = std::max(0.0f, std::min(cameraY, static_cast<float>(worldHeight - screenHeight)));
    } else {
        cameraY = -(screenHeight - worldHeight) / 2.0f;
    }
}

void GameScreen::update(float deltaTime) {
    if (paused) return;
    
    player.update(deltaTime);
    
    // Keep player in world bounds
    player.x = std::max(0.0f, std::min(player.x, static_cast<float>(worldWidth) - player.width));
    player.y = std::max(0.0f, std::min(player.y, static_cast<float>(worldHeight) - player.height));
    
    updateCamera();
}

void GameScreen::render(SDL_Renderer *renderer) {
    if (!renderer) return;
    
    // Draw background (slightly different from clear color)
    SDL_SetRenderDrawColor(renderer, 25, 25, 35, 255);
    SDL_FRect bgRect = {0, 0, static_cast<float>(screenWidth), static_cast<float>(screenHeight)};
    SDL_RenderFillRect(renderer, &bgRect);
    
    // Draw background grid
    int gridSize = 64;
    SDL_SetRenderDrawColor(renderer, 50, 50, 60, 255);
    
    int startX = static_cast<int>(cameraX) / gridSize * gridSize;
    int startY = static_cast<int>(cameraY) / gridSize * gridSize;
    
    for (int x = startX; x <= cameraX + screenWidth + gridSize; x += gridSize) {
        float screenX = x - cameraX;
        SDL_RenderLine(renderer, screenX, 0, screenX, static_cast<float>(screenHeight));
    }
    
    for (int y = startY; y <= cameraY + screenHeight + gridSize; y += gridSize) {
        float screenY = y - cameraY;
        SDL_RenderLine(renderer, 0, screenY, static_cast<float>(screenWidth), screenY);
    }
    
    // Draw world boundary
    SDL_SetRenderDrawColor(renderer, 150, 80, 80, 255);
    SDL_FRect worldBorder = {
        -cameraX,
        -cameraY,
        static_cast<float>(worldWidth),
        static_cast<float>(worldHeight)
    };
    SDL_RenderRect(renderer, &worldBorder);
    
    // Draw player at screen position
    SDL_SetRenderDrawColor(renderer, 100, 200, 100, 255);
    SDL_FRect playerRect = {
        player.x - cameraX,
        player.y - cameraY,
        player.width,
        player.height
    };
    SDL_RenderFillRect(renderer, &playerRect);
    
    // Draw player outline
    SDL_SetRenderDrawColor(renderer, 50, 150, 50, 255);
    SDL_RenderRect(renderer, &playerRect);
    
    // Render pause menu overlay
    if (paused) {
        // Dim background
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 150);
        SDL_FRect overlay = {0, 0, static_cast<float>(screenWidth), static_cast<float>(screenHeight)};
        SDL_RenderFillRect(renderer, &overlay);
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
        
        // Draw pause menu
        if (pauseMenu) {
            pauseMenu->render(renderer);
        }
    }
}

bool GameScreen::handleEvent(SDL_Event &event) {
    if (paused) {
        // Handle pause menu input
        if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE) {
            paused = false;
            return true;
        }
        
        return Screen::handleEvent(event);
    }
    
    // Gameplay input
    if (event.type == SDL_EVENT_KEY_DOWN) {
        switch (event.key.key) {
            case SDLK_W:
            case SDLK_UP:
                player.movingUp = true;
                return true;
            case SDLK_S:
            case SDLK_DOWN:
                player.movingDown = true;
                return true;
            case SDLK_A:
            case SDLK_LEFT:
                player.movingLeft = true;
                return true;
            case SDLK_D:
            case SDLK_RIGHT:
                player.movingRight = true;
                return true;
            case SDLK_ESCAPE:
                paused = true;
                return true;
        }
    }
    
    if (event.type == SDL_EVENT_KEY_UP) {
        switch (event.key.key) {
            case SDLK_W:
            case SDLK_UP:
                player.movingUp = false;
                return true;
            case SDLK_S:
            case SDLK_DOWN:
                player.movingDown = false;
                return true;
            case SDLK_A:
            case SDLK_LEFT:
                player.movingLeft = false;
                return true;
            case SDLK_D:
            case SDLK_RIGHT:
                player.movingRight = false;
                return true;
        }
    }
    
    return false;
}