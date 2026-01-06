#ifndef SCREEN_HPP
#define SCREEN_HPP

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <vector>
#include <string>
#include <memory>
#include "menu.hpp"
#include "slider.hpp"

class Screen {
private:
    std::vector<std::unique_ptr<Menu>> menus;
    std::vector<std::unique_ptr<Slider>> sliders;
    
public:
    Screen();
    ~Screen();
    
    Menu* addMenu(std::vector<std::string> items);
    Slider* addSlider(const std::string &label, float initialValue = 0.5f);
    
    void render(SDL_Renderer *renderer);
    void handleMouseMove(float x, float y);
    bool handleMouseDown(float x, float y);
    bool handleMouseUp(float x, float y);
    Menu* getActiveMenu();
    
    void cleanup();
};

#endif
