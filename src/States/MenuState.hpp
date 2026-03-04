#pragma once
#include "GameState.hpp"
#include "MainGameState.hpp"
#include "../Core/StateMachine.hpp"

extern "C" {
    #include <raylib.h>
}

class MenuState : public GameState {
public:
    MenuState();
    ~MenuState();

    void init() override;
    void handleInput() override;
    void update(float deltaTime) override;
    void render() override;
    
    void pause() override {}
    void resume() override {}

private:
    // --- Texturas ---
    Texture2D bgTexture;
    Texture2D lightning1;
    Texture2D lightning2;
    Texture2D brandTexture;
    Texture2D btnStart;
    Texture2D btnExit;
    Texture2D selector;
    Texture2D charSprite;

    // --- Estado del Menú ---
    int selectedOption; // 0 = Iniciar, 1 = Salir

    // --- Animación del Personaje ---
    int charFrame;
    float charTimer;
    const int charMaxFrames = 4;
    const float charFrameTime = 0.15f;

    // --- Efecto de Relámpago ---
    float lightningTimer;
    bool isFlashing;
    float flashIntensity;
    int activeLightning; // 1 = izquierda, 2 = derecha
};