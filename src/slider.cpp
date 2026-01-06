#include "slider.hpp"
#include <algorithm>

Slider::Slider(const std::string &labelText, float initialValue) 
    : value(initialValue), label(labelText) {}

Slider::~Slider() {}

void Slider::setPosition(float posX, float posY) {
    x = posX;
    y = posY;
}

void Slider::setFont(TTF_Font *sharedFont) {
    font = sharedFont;
}

void Slider::setValue(float newValue) {
    value = std::clamp(newValue, 0.0f, 1.0f);
}

float Slider::getValue() {
    return value;
}

void Slider::render(SDL_Renderer *renderer) {
    if (!renderer) return;
    
    // Draw label
    if (font) {
        SDL_Color textColor = {255, 255, 255, 255};
        SDL_Surface *surface = TTF_RenderText_Blended(font, label.c_str(), 0, textColor);
        if (surface) {
            SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
            if (texture) {
                SDL_FRect textRect = {x, y - 30, static_cast<float>(surface->w), static_cast<float>(surface->h)};
                SDL_RenderTexture(renderer, texture, NULL, &textRect);
                SDL_DestroyTexture(texture);
            }
            SDL_DestroySurface(surface);
        }
    }
    
    // Draw track (background)
    SDL_FRect trackRect = {x, y, width, height};
    SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
    SDL_RenderFillRect(renderer, &trackRect);
    
    // Draw filled portion
    SDL_FRect filledRect = {x, y, width * value, height};
    SDL_SetRenderDrawColor(renderer, 50, 150, 255, 255);
    SDL_RenderFillRect(renderer, &filledRect);
    
    // Draw handle
    float handleX = x + (width * value) - 8;
    SDL_FRect handleRect = {handleX, y - 5, 16, height + 10};
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &handleRect);
}

bool Slider::handleMouseDown(float mouseX, float mouseY) {
    if (mouseX >= x && mouseX <= x + width &&
        mouseY >= y - 5 && mouseY <= y + height + 5) {
        dragging = true;
        value = std::clamp((mouseX - x) / width, 0.0f, 1.0f);
        if (onChange) {
            onChange(value);
        }
        return true;
    }
    return false;
}

bool Slider::handleMouseUp(float mouseX, float mouseY) {
    if (dragging) {
        dragging = false;
        return true;
    }
    return false;
}

bool Slider::handleMouseMove(float mouseX, float mouseY) {
    if (dragging) {
        value = std::clamp((mouseX - x) / width, 0.0f, 1.0f);
        if (onChange) {
            onChange(value);
        }
        return true;
    }
    return false;
}