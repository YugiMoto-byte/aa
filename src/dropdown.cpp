#include "dropdown.hpp"
#include <algorithm>

Dropdown::Dropdown(const std::string &labelText, std::vector<std::string> opts)
    : label(labelText), options(opts) {}

Dropdown::~Dropdown() {}

void Dropdown::setPosition(float posX, float posY) {
    x = posX;
    y = posY;
}

void Dropdown::setFont(TTF_Font *sharedFont) {
    font = sharedFont;
    if (font) {
        recalculateWidth();
    }
}

void Dropdown::setSelectedIndex(int index) {
    if (index >= 0 && index < static_cast<int>(options.size())) {
        selectedIndex = index;
        scrollToSelected();
    }
}

void Dropdown::setScreenHeight(int height) {
    screenHeight = height;
}

int Dropdown::getSelectedIndex() {
    return selectedIndex;
}

std::string Dropdown::getSelected() {
    if (selectedIndex >= 0 && selectedIndex < static_cast<int>(options.size())) {
        return options[selectedIndex];
    }
    return "";
}

float Dropdown::getLabelWidth() {
    if (!font || label.empty()) return 0;
    
    int textW = 0, textH = 0;
    TTF_GetStringSize(font, label.c_str(), 0, &textW, &textH);
    return static_cast<float>(textW);
}

float Dropdown::getBoxStartX() {
    float labelW = getLabelWidth();
    if (labelW > 0) {
        return x + labelW + labelGap;
    }
    return x;
}

float Dropdown::getTotalWidth() {
    return getLabelWidth() + labelGap + width;
}

int Dropdown::getMaxVisibleOptions() {
    // Calculate how many options can fit between dropdown and screen bottom
    float availableSpace = screenHeight - (y + height) - 20; // 20px margin
    int maxVisible = static_cast<int>(availableSpace / optionHeight);
    return std::max(3, std::min(maxVisible, static_cast<int>(options.size())));
}

float Dropdown::getExpandedHeight() {
    return height + (options.size() * optionHeight);
}

float Dropdown::getVisibleListHeight() {
    int visible = getMaxVisibleOptions();
    return visible * optionHeight;
}

void Dropdown::recalculateWidth() {
    if (!font || options.empty()) return;
    
    float maxWidth = 0;
    for (const auto &opt : options) {
        int textW = 0, textH = 0;
        TTF_GetStringSize(font, opt.c_str(), 0, &textW, &textH);
        if (textW > maxWidth) {
            maxWidth = static_cast<float>(textW);
        }
    }
    
    width = maxWidth + (padding * 2) + 30;
}

void Dropdown::scrollToSelected() {
    int maxVisible = getMaxVisibleOptions();
    if (selectedIndex < scrollOffset) {
        scrollOffset = selectedIndex;
    } else if (selectedIndex >= scrollOffset + maxVisible) {
        scrollOffset = selectedIndex - maxVisible + 1;
    }
}

bool Dropdown::isInsideMainBox(float mouseX, float mouseY) {
    float boxX = getBoxStartX();
    return mouseX >= boxX && mouseX <= boxX + width &&
           mouseY >= y && mouseY <= y + height;
}

bool Dropdown::isInsideDropdown(float mouseX, float mouseY) {
    if (!isOpen) return false;
    
    float boxX = getBoxStartX();
    float dropdownY = y + height;
    float listHeight = getVisibleListHeight();
    
    return mouseX >= boxX && mouseX <= boxX + width &&
           mouseY >= dropdownY && mouseY <= dropdownY + listHeight;
}

int Dropdown::getOptionAtPosition(float mouseX, float mouseY) {
    if (!isOpen) return -1;
    
    float boxX = getBoxStartX();
    float dropdownY = y + height;
    
    if (mouseX < boxX || mouseX > boxX + width) return -1;
    if (mouseY < dropdownY) return -1;
    
    int visibleIndex = static_cast<int>((mouseY - dropdownY) / optionHeight);
    int actualIndex = visibleIndex + scrollOffset;
    
    if (actualIndex >= 0 && actualIndex < static_cast<int>(options.size())) {
        return actualIndex;
    }
    return -1;
}

void Dropdown::renderBase(SDL_Renderer *renderer) {
    if (!renderer) return;
    
    float boxX = getBoxStartX();
    
    // Draw label
    if (font && !label.empty()) {
        SDL_Color textColor = {255, 255, 255, 255};
        SDL_Surface *surface = TTF_RenderText_Blended(font, label.c_str(), 0, textColor);
        if (surface) {
            SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
            if (texture) {
                float textY = y + (height - surface->h) / 2.0f;
                SDL_FRect textRect = {x, textY, static_cast<float>(surface->w), static_cast<float>(surface->h)};
                SDL_RenderTexture(renderer, texture, NULL, &textRect);
                SDL_DestroyTexture(texture);
            }
            SDL_DestroySurface(surface);
        }
    }
    
    // Draw main box
    SDL_FRect mainBox = {boxX, y, width, height};
    SDL_SetRenderDrawColor(renderer, 80, 80, 80, 255);
    SDL_RenderFillRect(renderer, &mainBox);
    
    // Draw selected text
    if (font && selectedIndex >= 0 && selectedIndex < static_cast<int>(options.size())) {
        SDL_Color textColor = {255, 255, 255, 255};
        SDL_Surface *surface = TTF_RenderText_Blended(font, options[selectedIndex].c_str(), 0, textColor);
        if (surface) {
            SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
            if (texture) {
                float textX = boxX + padding;
                float textY = y + (height - surface->h) / 2.0f;
                SDL_FRect textRect = {textX, textY, static_cast<float>(surface->w), static_cast<float>(surface->h)};
                SDL_RenderTexture(renderer, texture, NULL, &textRect);
                SDL_DestroyTexture(texture);
            }
            SDL_DestroySurface(surface);
        }
    }
    
    // Draw arrow
    float arrowX = boxX + width - 20;
    float arrowY = y + height / 2.0f;
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    if (isOpen) {
        SDL_RenderLine(renderer, arrowX, arrowY + 3, arrowX + 5, arrowY - 3);
        SDL_RenderLine(renderer, arrowX + 5, arrowY - 3, arrowX + 10, arrowY + 3);
    } else {
        SDL_RenderLine(renderer, arrowX, arrowY - 3, arrowX + 5, arrowY + 3);
        SDL_RenderLine(renderer, arrowX + 5, arrowY + 3, arrowX + 10, arrowY - 3);
    }
    
    // Draw border around main box
    SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
    SDL_RenderRect(renderer, &mainBox);
}

void Dropdown::renderList(SDL_Renderer *renderer) {
    if (!renderer || !isOpen || options.empty()) return;
    
    float boxX = getBoxStartX();
    float optY = y + height;
    int maxVisible = getMaxVisibleOptions();
    bool hasScroll = static_cast<int>(options.size()) > maxVisible;
    float listHeight = getVisibleListHeight();
    
    // Draw background for list
    SDL_FRect listBg = {boxX, optY, width, listHeight};
    SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255);
    SDL_RenderFillRect(renderer, &listBg);
    
    // Draw visible options
    for (int i = 0; i < maxVisible && (scrollOffset + i) < static_cast<int>(options.size()); i++) {
        int optIndex = scrollOffset + i;
        SDL_FRect optBox = {boxX, optY, width - (hasScroll ? 15 : 0), optionHeight};
        
        if (optIndex == hoveredIndex) {
            SDL_SetRenderDrawColor(renderer, 100, 100, 255, 255);
        } else if (optIndex == selectedIndex) {
            SDL_SetRenderDrawColor(renderer, 70, 70, 70, 255);
        } else {
            SDL_SetRenderDrawColor(renderer, 60, 60, 60, 255);
        }
        SDL_RenderFillRect(renderer, &optBox);
        
        if (font) {
            SDL_Color textColor = {255, 255, 255, 255};
            SDL_Surface *surface = TTF_RenderText_Blended(font, options[optIndex].c_str(), 0, textColor);
            if (surface) {
                SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
                if (texture) {
                    float textX = boxX + padding;
                    float textY = optY + (optionHeight - surface->h) / 2.0f;
                    SDL_FRect textRect = {textX, textY, static_cast<float>(surface->w), static_cast<float>(surface->h)};
                    SDL_RenderTexture(renderer, texture, NULL, &textRect);
                    SDL_DestroyTexture(texture);
                }
                SDL_DestroySurface(surface);
            }
        }
        
        optY += optionHeight;
    }
    
    // Draw scrollbar if needed
    if (hasScroll) {
        float scrollbarX = boxX + width - 12;
        float scrollbarHeight = listHeight;
        float thumbHeight = (static_cast<float>(maxVisible) / options.size()) * scrollbarHeight;
        float thumbY = (y + height) + (static_cast<float>(scrollOffset) / (options.size() - maxVisible)) * (scrollbarHeight - thumbHeight);
        
        // Scrollbar track
        SDL_FRect track = {scrollbarX, y + height, 10, scrollbarHeight};
        SDL_SetRenderDrawColor(renderer, 40, 40, 40, 255);
        SDL_RenderFillRect(renderer, &track);
        
        // Scrollbar thumb
        SDL_FRect thumb = {scrollbarX, thumbY, 10, thumbHeight};
        SDL_SetRenderDrawColor(renderer, 120, 120, 120, 255);
        SDL_RenderFillRect(renderer, &thumb);
    }
    
    // Draw border around dropdown
    SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
    SDL_FRect dropdownBorder = {boxX, y + height, width, listHeight};
    SDL_RenderRect(renderer, &dropdownBorder);
}

void Dropdown::render(SDL_Renderer *renderer) {
    renderBase(renderer);
    renderList(renderer);
}

bool Dropdown::handleMouseMove(float mouseX, float mouseY) {
    if (isOpen) {
        hoveredIndex = getOptionAtPosition(mouseX, mouseY);
        return isInsideDropdown(mouseX, mouseY) || isInsideMainBox(mouseX, mouseY);
    }
    return isInsideMainBox(mouseX, mouseY);
}

bool Dropdown::handleMouseDown(float mouseX, float mouseY) {
    if (isInsideMainBox(mouseX, mouseY)) {
        isOpen = !isOpen;
        if (isOpen) {
            scrollToSelected();
        }
        return true;
    }
    
    if (isOpen && isInsideDropdown(mouseX, mouseY)) {
        int index = getOptionAtPosition(mouseX, mouseY);
        if (index >= 0 && index != selectedIndex) {
            selectedIndex = index;
            if (onChange) {
                onChange(selectedIndex, options[selectedIndex]);
            }
        }
        isOpen = false;
        return true;
    }
    
    if (isOpen) {
        isOpen = false;
        return true;
    }
    
    return false;
}

bool Dropdown::handleMouseUp(float mouseX, float mouseY) {
    return false;
}

bool Dropdown::handleMouseWheel(float wheelY) {
    if (!isOpen) return false;
    
    int maxVisible = getMaxVisibleOptions();
    int maxScroll = std::max(0, static_cast<int>(options.size()) - maxVisible);
    
    scrollOffset -= static_cast<int>(wheelY);
    scrollOffset = std::max(0, std::min(scrollOffset, maxScroll));
    
    return true;
}