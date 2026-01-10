#include "screen.hpp"

Screen::Screen() {}

Screen::~Screen() {}

Menu* Screen::addMenu(std::vector<std::string> items) {
    menus.push_back(std::make_unique<Menu>(items));
    return menus.back().get();
}

Slider* Screen::addSlider(const std::string &label, float initialValue) {
    sliders.push_back(std::make_unique<Slider>(label, initialValue));
    return sliders.back().get();
}

Dropdown* Screen::addDropdown(const std::string &label, std::vector<std::string> options) {
    dropdowns.push_back(std::make_unique<Dropdown>(label, options));
    return dropdowns.back().get();
}

void Screen::render(SDL_Renderer *renderer) {
    for (auto &menu : menus) {
        menu->render(renderer);
    }
    for (auto &slider : sliders) {
        slider->render(renderer);
    }
    for (auto &dropdown : dropdowns) {
        dropdown->render(renderer);
    }
}

void Screen::handleMouseMove(float x, float y) {
    for (size_t i = 0; i < menus.size(); i++) {
        if (menus[i]->handleMouseMove(x, y)) {
            activeMenuIndex = i;
        }
    }
    for (auto &slider : sliders) {
        slider->handleMouseMove(x, y);
    }
    for (auto &dropdown : dropdowns) {
        dropdown->handleMouseMove(x, y);
    }
}

bool Screen::handleMouseDown(float x, float y) {
    for (auto &dropdown : dropdowns) {
        if (dropdown->handleMouseDown(x, y)) {
            return true;
        }
    }
    
    for (auto &slider : sliders) {
        if (slider->handleMouseDown(x, y)) {
            return true;
        }
    }
    
    for (size_t i = 0; i < menus.size(); i++) {
        if (menus[i]->handleMouseClick(x, y)) {
            activeMenuIndex = i;
            menus[i]->triggerSelection();
            return true;
        }
    }
    
    return false;
}

bool Screen::handleMouseUp(float x, float y) {
    for (auto &slider : sliders) {
        slider->handleMouseUp(x, y);
    }
    for (auto &dropdown : dropdowns) {
        dropdown->handleMouseUp(x, y);
    }
    return false;
}

bool Screen::handleMouseWheel(float wheelY) {
    for (auto &dropdown : dropdowns) {
        if (dropdown->handleMouseWheel(wheelY)) {
            return true;
        }
    }
    return false;
}

Menu* Screen::getActiveMenu() {
    if (activeMenuIndex >= 0 && activeMenuIndex < static_cast<int>(menus.size())) {
        return menus[activeMenuIndex].get();
    }
    if (!menus.empty()) {
        return menus[0].get();
    }
    return nullptr;
}

void Screen::nextMenu() {
    if (menus.empty()) return;
    
    if (activeMenuIndex >= 0 && activeMenuIndex < static_cast<int>(menus.size())) {
        menus[activeMenuIndex]->clearSelection();
    }
    
    activeMenuIndex = (activeMenuIndex + 1) % menus.size();
    menus[activeMenuIndex]->moveDown();
}

void Screen::prevMenu() {
    if (menus.empty()) return;
    
    if (activeMenuIndex >= 0 && activeMenuIndex < static_cast<int>(menus.size())) {
        menus[activeMenuIndex]->clearSelection();
    }
    
    activeMenuIndex = (activeMenuIndex - 1 + menus.size()) % menus.size();
    menus[activeMenuIndex]->moveUp();
}

int Screen::getMenuCount() {
    return menus.size();
}

void Screen::cleanup() {
    for (auto &menu : menus) {
        menu->cleanup();
    }
}