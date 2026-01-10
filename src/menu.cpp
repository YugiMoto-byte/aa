#include "menu.hpp"
#include <iostream>

Menu::Menu(std::vector<std::string> menuItems) : items(menuItems) {}

Menu::~Menu() {}

bool Menu::loadFont(const char *path, int size) {
    font = TTF_OpenFont(path, size);
    if (!font) {
        std::cerr << "Failed to load font: " << SDL_GetError() << std::endl;
        return false;
    }
    recalculateWidth();
    return true;
}

void Menu::setFont(TTF_Font *sharedFont) {
    font = sharedFont;
    recalculateWidth();
}

void Menu::setPosition(float posX, float posY) {
    x = posX;
    y = posY;
}

void Menu::moveUp() {
    if (selected == -1) {
        selected = 0;
    } else {
        selected = (selected - 1 + items.size()) % items.size();
    }
}

void Menu::moveDown() {
    if (selected == -1) {
        selected = 0;
    } else {
        selected = (selected + 1) % items.size();
    }
}

void Menu::clearSelection() {
    selected = -1;
}

std::string Menu::getSelected() {
    if (selected >= 0 && selected < static_cast<int>(items.size())) {
        return items[selected];
    }
    return "";
}

int Menu::getSelectedIndex() {
    return selected;
}

void Menu::triggerSelection() {
    if (onSelect && selected >= 0 && selected < static_cast<int>(items.size())) {
        onSelect(selected, items[selected]);
    }
}

void Menu::render(SDL_Renderer *renderer) {
    if (!renderer) return;
    
    for (size_t i = 0; i < items.size(); i++) {
        // Skip empty placeholder items
        if (items[i].empty()) continue;
        
        SDL_FRect rect = {x, y + i * itemSpacing, itemWidth, itemHeight};
        
        if (i == static_cast<size_t>(selected)) {
            SDL_SetRenderDrawColor(renderer, 100, 100, 255, 255);
        } else {
            SDL_SetRenderDrawColor(renderer, 80, 80, 80, 255);
        }
        SDL_RenderFillRect(renderer, &rect);
        
        if (font) {
            SDL_Color textColor = {255, 255, 255, 255};
            SDL_Surface *surface = TTF_RenderText_Blended(font, items[i].c_str(), 0, textColor);
            if (surface) {
                SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
                if (texture) {
                    float textW = static_cast<float>(surface->w);
                    float textH = static_cast<float>(surface->h);
                    float textX = rect.x + (rect.w - textW) / 2;
                    float textY = rect.y + (rect.h - textH) / 2;
                    SDL_FRect textRect = {textX, textY, textW, textH};
                    SDL_RenderTexture(renderer, texture, NULL, &textRect);
                    SDL_DestroyTexture(texture);
                }
                SDL_DestroySurface(surface);
            }
        }
    }
}

bool Menu::handleMouseMove(float mouseX, float mouseY) {
    for (size_t i = 0; i < items.size(); i++) {
        // Skip empty placeholder items
        if (items[i].empty()) continue;
        
        float itemY = y + i * itemSpacing;
        
        if (mouseX >= x && mouseX <= x + itemWidth &&
            mouseY >= itemY && mouseY <= itemY + itemHeight) {
            selected = i;
            return true;
        }
    }
    clearSelection();
    return false;
}

bool Menu::handleMouseClick(float mouseX, float mouseY) {
    for (size_t i = 0; i < items.size(); i++) {
        // Skip empty placeholder items
        if (items[i].empty()) continue;
        
        float itemY = y + i * itemSpacing;
        
        if (mouseX >= x && mouseX <= x + itemWidth &&
            mouseY >= itemY && mouseY <= itemY + itemHeight) {
            selected = i;
            return true;
        }
    }
    return false;
}

void Menu::recalculateWidth() {
    if (!font) return;
    
    float maxWidth = 0;
    for (const auto &item : items) {
        // Skip empty items
        if (item.empty()) continue;
        
        int textW, textH;
        TTF_GetStringSize(font, item.c_str(), 0, &textW, &textH);
        if (textW > maxWidth) {
            maxWidth = static_cast<float>(textW);
        }
    }
    
    itemWidth = maxWidth + (padding * 2);
}

void Menu::cleanup() {
    // Don't close font here if using shared font
}