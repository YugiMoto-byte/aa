#ifndef DROPDOWN_HPP
#define DROPDOWN_HPP

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <vector>
#include <string>
#include <functional>

class Dropdown {
public:
    std::string label;
    std::vector<std::string> options;
    int selectedIndex = 0;
    float x = 0;
    float y = 0;
    float width = 200;
    float height = 40;
    float optionHeight = 35;
    float padding = 10;
    float labelGap = 20;
    float maxVisibleOptions = 6;
    TTF_Font *font = nullptr;
    bool isOpen = false;
    int hoveredIndex = -1;
    int scrollOffset = 0;
    int screenHeight = 720;
    
    std::function<void(int index, const std::string &option)> onChange;
    
    Dropdown(const std::string &labelText, std::vector<std::string> opts);
    ~Dropdown();
    
    void setPosition(float posX, float posY);
    void setFont(TTF_Font *sharedFont);
    void setSelectedIndex(int index);
    void setScreenHeight(int height);
    int getSelectedIndex();
    std::string getSelected();
    float getTotalWidth();
    float getExpandedHeight();
    float getVisibleListHeight();
    void recalculateWidth();
    
    void render(SDL_Renderer *renderer);
    void renderBase(SDL_Renderer *renderer);
    void renderList(SDL_Renderer *renderer);
    
    bool handleMouseMove(float mouseX, float mouseY);
    bool handleMouseDown(float mouseX, float mouseY);
    bool handleMouseUp(float mouseX, float mouseY);
    bool handleMouseWheel(float wheelY);
    
private:
    float getLabelWidth();
    float getBoxStartX();
    bool isInsideMainBox(float mouseX, float mouseY);
    bool isInsideDropdown(float mouseX, float mouseY);
    int getOptionAtPosition(float mouseX, float mouseY);
    int getMaxVisibleOptions();
    void scrollToSelected();
};

#endif