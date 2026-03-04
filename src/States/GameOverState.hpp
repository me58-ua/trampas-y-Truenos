#pragma once
#include "GameState.hpp"

extern "C" {
    #include <raylib.h>
}

class GameOverState : public GameState {
public:
    GameOverState(int score, int timeSeconds);
    ~GameOverState();
    
    void init() override {}
    void handleInput() override;
    void update(float deltaTime) override {}
    void render() override;
    void pause() override {}
    void resume() override {}

private:
    int finalScore;
    int gameTime; 
    int selectedOption; 
    
    Texture2D skullSelector;      
    Texture2D letterGameOver;    
    Texture2D skullGameOver;  
    Texture2D gameBackground;    
    
    const int BASE_W = 450, BASE_H = 800;
    
    Vector2 getPos(float x, float y);
    float getScale(float s);
    
    void captureGameBackground();
};