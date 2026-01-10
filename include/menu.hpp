#ifndef MENU_HPP
#define MENU_HPP

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <vector>
#include <string>
#include <functional>

class Menu {
public:
    std::vector<std::string> items;
    int selected = -1;
    float x = 0;
    float y = 0;
    float itemWidth = 200;
    float itemHeight = 60;
    float itemSpacing = 80;
    float padding = 40;  // Padding on each side of text
    TTF_Font *font = nullptr;
    
    std::function<void(int index, const std::string &item)> onSelect;
    
    Menu(std::vector<std::string> menuItems);
    ~Menu();
    bool loadFont(const char *path, int size);
    void setFont(TTF_Font *sharedFont);
    void setPosition(float posX, float posY);
    void moveUp();
    void moveDown();
    void clearSelection();
    std::string getSelected();
    int getSelectedIndex();
    void triggerSelection();
    void render(SDL_Renderer *renderer);
    bool handleMouseMove(float mouseX, float mouseY);
    bool handleMouseClick(float mouseX, float mouseY);
    void cleanup();
    void recalculateWidth();  // New method
};

#endif