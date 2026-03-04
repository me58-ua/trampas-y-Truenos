#include "GameOverState.hpp"
#include "../Core/StateMachine.hpp"
#include "MainGameState.hpp"
#include "../Systems/InputSystem.hpp"
#include "../Systems/AudioSystem.hpp"
#include "../i18n.hpp"


extern "C" {
    #include <raylib.h>
}

GameOverState::GameOverState(int score, int timeSeconds) 
    : finalScore(score), gameTime(timeSeconds), selectedOption(0) {
    
    skullSelector = LoadTexture("assets/sprites/skull_selector.png");
    letterGameOver = LoadTexture("assets/sprites/letter_gameover.png");
    skullGameOver = LoadTexture("assets/sprites/skull_gameover.png"); 
    gameBackground = {0};
    
    // Capturar el fondo del juego actual
    captureGameBackground();
    
    // Reproducir sonido de Game Over
    AudioSystem::getInstance().playGameOver();
}

GameOverState::~GameOverState() {
    if (skullSelector.id != 0) UnloadTexture(skullSelector);
    if (letterGameOver.id != 0) UnloadTexture(letterGameOver);
    if (skullGameOver.id != 0) UnloadTexture(skullGameOver); 
    if (gameBackground.id != 0) UnloadTexture(gameBackground);
}

void GameOverState::captureGameBackground() {
    // Crear una textura del fondo actual del juego
    int screenWidth = GetScreenWidth();
    int screenHeight = GetScreenHeight();
    Image screenshot = LoadImageFromScreen();
    gameBackground = LoadTextureFromImage(screenshot);
    UnloadImage(screenshot);
}

Vector2 GameOverState::getPos(float x, float y) {
    return {x * static_cast<float>(GetScreenWidth()) / BASE_W, 
            y * static_cast<float>(GetScreenHeight()) / BASE_H};
}

float GameOverState::getScale(float s) {
    return s * ((static_cast<float>(GetScreenWidth())/BASE_W + 
                static_cast<float>(GetScreenHeight())/BASE_H) / 2);
}

void GameOverState::handleInput() {
    // Navegación horizontal
    if (InputSystem::isLeftPressed() || InputSystem::isRightPressed()) {
        selectedOption = !selectedOption;
        AudioSystem::getInstance().playButtonSound();
    }
    
    // Selección
    if (InputSystem::isConfirmPressed()) {
        AudioSystem::getInstance().playEnterSound();

        if (selectedOption == 0) { // SI
            this->state_machine->add_state(std::make_unique<MainGameState>(), true);
        } else { // NO
            this->state_machine->remove_state(true);
        }
    }
    
    // Cancelar (salir directamente = NO)
    if (InputSystem::isCancelPressed()) {
        AudioSystem::getInstance().playEnterSound();
        this->state_machine->remove_state(true);
    }
}

void GameOverState::render() {
    BeginDrawing();
    
    if (gameBackground.id != 0) {
        DrawTexture(gameBackground, 0, 0, ColorAlpha(WHITE, 0.7f)); 
    }
    
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Color{0, 0, 0, 120});

    char scoreText[32];
    snprintf(scoreText, sizeof(scoreText), _("PUNTAJE FINAL: %d"), finalScore);
    float scoreFontSize = getScale(28);
    float scoreTextWidth = MeasureText(scoreText, scoreFontSize);
    Vector2 scorePos = {
        static_cast<float>(GetScreenWidth())/2.0f,
        GetScreenHeight()/2.0f - getScale(250)  
    };
    
    DrawText(scoreText, scorePos.x - scoreTextWidth/2, scorePos.y, scoreFontSize, WHITE);
    
    if (letterGameOver.id != 0) {
        float gameOverScale = getScale(1.3f);
        float gameOverWidth = static_cast<float>(letterGameOver.width) * gameOverScale;
        float gameOverHeight = static_cast<float>(letterGameOver.height) * gameOverScale;
        Vector2 gameOverPos = {
            GetScreenWidth()/2.0f - gameOverWidth/2.0f,
            GetScreenHeight()/2.0f - getScale(180) 
        };
        
        DrawTexturePro(letterGameOver,
            {0, 0, static_cast<float>(letterGameOver.width), static_cast<float>(letterGameOver.height)},
            {gameOverPos.x, gameOverPos.y, gameOverWidth, gameOverHeight},
            {0, 0}, 0, WHITE);
    }
    
    if (skullGameOver.id != 0) {
        float skullScale = getScale(0.8f); 
        float skullWidth = static_cast<float>(skullGameOver.width) * skullScale;
        float skullHeight = static_cast<float>(skullGameOver.height) * skullScale;
        Vector2 skullPos = {
            GetScreenWidth()/2.0f - skullWidth/2.0f,
            GetScreenHeight()/2.0f - getScale(-80) 
        };
        
        DrawTexturePro(skullGameOver,
            {0, 0, static_cast<float>(skullGameOver.width), static_cast<float>(skullGameOver.height)},
            {skullPos.x, skullPos.y, skullWidth, skullHeight},
            {0, 0}, 0, WHITE);
    }
    
    Vector2 questionPos = {
        static_cast<float>(GetScreenWidth())/2.0f,
        static_cast<float>(GetScreenHeight())/2.0f + getScale(170) 
    };
    float fs3 = getScale(24);
    const char* q = _("¿ JUGAR DE NUEVO ?");
    float w4 = MeasureText(q, fs3);
    
    DrawText(q, questionPos.x - w4/2, questionPos.y, fs3, WHITE);
    
    // 6. BOTONES SI y NO - CON CALAVERA QUE SE MUEVE
    Vector2 center = {
        static_cast<float>(GetScreenWidth())/2.0f,
        static_cast<float>(GetScreenHeight())/2.0f + getScale(240)
    };
    float spacing = getScale(100); // Más espacio
    float fs4 = getScale(28); 
    
    Vector2 yesPos = {center.x - spacing, center.y};
    Vector2 noPos = {center.x + spacing, center.y};
    
    // Dibujar calavera selector EN MEDIO DE LOS BOTONES
    if (skullSelector.id != 0) {
        float selSize = getScale(24); 
        
        // Posición de la calavera (se mueve entre SI y NO)
        Vector2 skullPos;
        if (selectedOption == 0) { // Calavera en SI
            skullPos = {yesPos.x - selSize - getScale(20), center.y};
        } else { // Calavera en NO
            skullPos = {noPos.x - selSize - getScale(20), center.y};
        }
        
        DrawTexturePro(skullSelector, 
            {0, 0, static_cast<float>(skullSelector.width), static_cast<float>(skullSelector.height)},
            {skullPos.x, skullPos.y - selSize/2, selSize, selSize}, 
            {0, 0}, 0, WHITE);
    }
    
    // Botón SI (SIN fondo verde)
    const char* yes = _("SI");
    float yw = MeasureText(yes, fs4);
    DrawText(yes, yesPos.x - yw/2, yesPos.y - fs4/2, fs4, WHITE);
    
    // Botón NO (SIN fondo verde)
    const char* no = _("NO");
    float nw = MeasureText(no, fs4);
    DrawText(no, noPos.x - nw/2, noPos.y - fs4/2, fs4, WHITE);
    
    EndDrawing();
}