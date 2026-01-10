#ifndef SLIDER_HPP
#define SLIDER_HPP

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>
#include <functional>

class Slider {
public:
    std::string label;
    float x = 0;
    float y = 0;
    float barWidth = 200;
    float barHeight = 20;
    float labelGap = 20;  // Gap between label and bar
    float value = 0.5f;
    TTF_Font *font = nullptr;
    bool dragging = false;
    
    std::function<void(float value)> onChange;
    
    Slider(const std::string &labelText, float initialValue = 0.5f);
    ~Slider();
    void setPosition(float posX, float posY);
    void setFont(TTF_Font *sharedFont);
    void setValue(float newValue);
    float getValue();
    float getTotalWidth();
    void render(SDL_Renderer *renderer);
    bool handleMouseDown(float mouseX, float mouseY);
    bool handleMouseUp(float mouseX, float mouseY);
    bool handleMouseMove(float mouseX, float mouseY);
    
private:
    float getLabelWidth();
    float getBarStartX();
};

#endif