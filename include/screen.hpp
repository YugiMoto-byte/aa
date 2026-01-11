#ifndef SCREEN_HPP
#define SCREEN_HPP

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <vector>
#include <string>
#include <memory>
#include "menu.hpp"
#include "slider.hpp"
#include "dropdown.hpp"

class Screen {
protected:
    std::vector<std::unique_ptr<Menu>> menus;
    std::vector<std::unique_ptr<Slider>> sliders;
    std::vector<std::unique_ptr<Dropdown>> dropdowns;
    int activeMenuIndex = 0;
    
    // Helper methods for derived classes
    void handleMenuMouseMove(float x, float y);
    bool handleMenuMouseDown(float x, float y);
    void handleMenuMouseUp(float x, float y);
    bool handleMenuMouseWheel(float wheelY);
    void handleMenuKeyDown(SDL_Keycode key);
    
public:
    Screen();
    virtual ~Screen();
    
    Menu* addMenu(std::vector<std::string> items);
    Slider* addSlider(const std::string &label, float initialValue = 0.5f);
    Dropdown* addDropdown(const std::string &label, std::vector<std::string> options);
    
    virtual void render(SDL_Renderer *renderer);
    virtual bool handleEvent(SDL_Event &event);
    
    Menu* getActiveMenu();
    void nextMenu();
    void prevMenu();
    int getMenuCount();
    
    void cleanup();
};

#endif