#pragma once
#include "GameState.hpp"
#include "MainGameState.hpp"
#include "../Core/StateMachine.hpp"

extern "C" {
    #include <raylib.h>
}

class LogoState : public GameState {
public:
    LogoState();
    ~LogoState();

    void init() override;
    void handleInput() override;
    void update(float deltaTime) override;
    void render() override;
    
    void pause() override {}
    void resume() override {}

private:
    // Timer general
    float stateTimer;
    
    // Opacidades para fade-in (0.0 = invisible, 1.0 = visible)
    float bgAlpha;
    float devAlpha;
    float logoAlpha;
    float textAlpha;
    
    // Variables para el efecto de relámpago
    float lightningTimer;   // Tiempo hasta el próximo rayo
    bool isFlashing;        // Si está ocurriendo un destello ahora
    float flashIntensity;   // Intensidad del destello (1.0 = blanco total, 0.0 = normal)

    // Variable para el efecto de latido del texto
    float pulseTimer;
    
    // Control de transición
    bool canTransition;

    // Texturas
    Texture2D bgTexture;
    Texture2D logoTexture;
    Texture2D devTexture;
};