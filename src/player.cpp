#include "player.hpp"
#include <cmath>

Player::Player() {}

Player::~Player() {}

void Player::setPosition(float posX, float posY) {
    x = posX;
    y = posY;
}

void Player::update(float deltaTime) {
    float dx = 0;
    float dy = 0;
    
    if (movingUp) dy -= 1;
    if (movingDown) dy += 1;
    if (movingLeft) dx -= 1;
    if (movingRight) dx += 1;
    
    // Normalize diagonal movement
    if (dx != 0 && dy != 0) {
        float length = sqrt(dx * dx + dy * dy);
        dx /= length;
        dy /= length;
    }
    
    x += dx * speed * deltaTime;
    y += dy * speed * deltaTime;
}

void Player::render(SDL_Renderer *renderer) {
    if (!renderer) return;
    
    SDL_FRect rect = {x, y, width, height};
    SDL_SetRenderDrawColor(renderer, 100, 200, 100, 255);
    SDL_RenderFillRect(renderer, &rect);
    
    SDL_SetRenderDrawColor(renderer, 50, 150, 50, 255);
    SDL_RenderRect(renderer, &rect);
}

float Player::getCenterX() {
    return x + width / 2.0f;
}

float Player::getCenterY() {
    return y + height / 2.0f;
}