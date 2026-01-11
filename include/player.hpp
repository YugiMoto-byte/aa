#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <SDL3/SDL.h>

class Player {
public:
    float x = 0;
    float y = 0;
    float width = 32;
    float height = 32;
    float speed = 300.0f;
    
    // Movement state
    bool movingUp = false;
    bool movingDown = false;
    bool movingLeft = false;
    bool movingRight = false;
    
    Player();
    ~Player();
    
    void setPosition(float posX, float posY);
    void update(float deltaTime);
    void render(SDL_Renderer *renderer);
    
    float getCenterX();
    float getCenterY();
};

#endif
