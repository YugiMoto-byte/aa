#include "slider.hpp"
#include <algorithm>

Slider::Slider(const std::string &labelText, float initialValue) 
    : label(labelText), value(initialValue) {}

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

float Slider::getLabelWidth() {
    if (!font) return 0;
    
    int textW, textH;
    TTF_GetStringSize(font, label.c_str(), 0, &textW, &textH);
    return static_cast<float>(textW);
}

float Slider::getBarStartX() {
    return x + getLabelWidth() + labelGap;
}

float Slider::getTotalWidth() {
    return getLabelWidth() + labelGap + barWidth;
}

void Slider::render(SDL_Renderer *renderer) {
    if (!renderer) return;
    
    float barX = getBarStartX();
    
    // Draw label on the left
    if (font) {
        SDL_Color textColor = {255, 255, 255, 255};
        SDL_Surface *surface = TTF_RenderText_Blended(font, label.c_str(), 0, textColor);
        if (surface) {
            SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
            if (texture) {
                float textY = y + (barHeight - surface->h) / 2.0f;
                SDL_FRect textRect = {x, textY, static_cast<float>(surface->w), static_cast<float>(surface->h)};
                SDL_RenderTexture(renderer, texture, NULL, &textRect);
                SDL_DestroyTexture(texture);
            }
            SDL_DestroySurface(surface);
        }
    }
    
    // Draw track (background)
    SDL_FRect trackRect = {barX, y, barWidth, barHeight};
    SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
    SDL_RenderFillRect(renderer, &trackRect);
    
    // Draw filled portion
    SDL_FRect filledRect = {barX, y, barWidth * value, barHeight};
    SDL_SetRenderDrawColor(renderer, 50, 150, 255, 255);
    SDL_RenderFillRect(renderer, &filledRect);
    
    // Draw handle
    float handleX = barX + (barWidth * value) - 8;
    SDL_FRect handleRect = {handleX, y - 5, 16, barHeight + 10};
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &handleRect);
}

bool Slider::handleMouseDown(float mouseX, float mouseY) {
    float barX = getBarStartX();
    
    if (mouseX >= barX && mouseX <= barX + barWidth &&
        mouseY >= y - 5 && mouseY <= y + barHeight + 5) {
        dragging = true;
        value = std::clamp((mouseX - barX) / barWidth, 0.0f, 1.0f);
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
        float barX = getBarStartX();
        value = std::clamp((mouseX - barX) / barWidth, 0.0f, 1.0f);
        if (onChange) {
            onChange(value);
        }
        return true;
    }
    return false;
}