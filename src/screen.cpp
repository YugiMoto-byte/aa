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

void Screen::render(SDL_Renderer *renderer) {
    for (auto &menu : menus) {
        menu->render(renderer);
    }
    for (auto &slider : sliders) {
        slider->render(renderer);
    }
}

void Screen::handleMouseMove(float x, float y) {
    for (auto &menu : menus) {
        menu->handleMouseMove(x, y);
    }
    for (auto &slider : sliders) {
        slider->handleMouseMove(x, y);
    }
}

bool Screen::handleMouseDown(float x, float y) {
    for (auto &slider : sliders) {
        if (slider->handleMouseDown(x, y)) {
            return true;
        }
    }
    for (auto &menu : menus) {
        if (menu->handleMouseClick(x, y)) {
            menu->triggerSelection();
            return true;
        }
    }
    return false;
}

bool Screen::handleMouseUp(float x, float y) {
    for (auto &slider : sliders) {
        slider->handleMouseUp(x, y);
    }
    return false;
}

Menu* Screen::getActiveMenu() {
    if (!menus.empty()) {
        return menus[0].get();
    }
    return nullptr;
}

void Screen::cleanup() {
    for (auto &menu : menus) {
        menu->cleanup();
    }
}
