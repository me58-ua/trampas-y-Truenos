#include "MenuState.hpp"
#include "../Systems/InputSystem.hpp"
#include "../Systems/AudioSystem.hpp"
#include "../i18n.hpp"
#include <cmath>

MenuState::MenuState() {
    // Inicializar todo a 0
    bgTexture = { 0 };
    lightning1 = { 0 };
    lightning2 = { 0 };
    brandTexture = { 0 };
    btnStart = { 0 };
    btnExit = { 0 };
    selector = { 0 };
    charSprite = { 0 };

    selectedOption = 0;
    
    charFrame = 0;
    charTimer = 0.0f;
    
    lightningTimer = 1.0f;
    isFlashing = false;
    flashIntensity = 0.0f;
    activeLightning = 0;
}

MenuState::~MenuState() {
    UnloadTexture(bgTexture);
    UnloadTexture(lightning1);
    UnloadTexture(lightning2);
    UnloadTexture(brandTexture);
    UnloadTexture(btnStart);
    UnloadTexture(btnExit);
    UnloadTexture(selector);
    UnloadTexture(charSprite);
}

void MenuState::init() {
    bgTexture = LoadTexture("assets/sprites/bg_start_alone.png");
    lightning1 = LoadTexture("assets/sprites/lightning_1.png");
    lightning2 = LoadTexture("assets/sprites/lightning_2.png");
    brandTexture = LoadTexture("assets/sprites/brand_start_tyt.png");
    btnStart = LoadTexture("assets/sprites/btn_start.png");
    btnExit = LoadTexture("assets/sprites/btn_exit.png");
    selector = LoadTexture("assets/sprites/skull_selector.png");
    charSprite = LoadTexture("assets/sprites/sprite_character.png");
    
    AudioSystem::getInstance().playMenuMusic();
    AudioSystem::getInstance().playThunderMusic();
}

void MenuState::handleInput() {
    // Navegación
    if (InputSystem::isUpPressed()) {
        if (selectedOption > 0) {
            selectedOption--;
            AudioSystem::getInstance().playButtonSound();
        }
    }
    if (InputSystem::isDownPressed()) {
        if (selectedOption < 1) {
            selectedOption++;
            AudioSystem::getInstance().playButtonSound();
        }
    }
    
    // Selección
    if (InputSystem::isConfirmPressed()) {
        AudioSystem::getInstance().playEnterSound();
        AudioSystem::getInstance().stopMenuMusic();
        
        if (selectedOption == 0) {
            this->state_machine->add_state(std::make_unique<MainGameState>(), true);
        } else {
            this->state_machine->remove_state(true);
        }
    }
    
    // Cancelar (salir directamente)
    if (InputSystem::isCancelPressed()) {
        AudioSystem::getInstance().playEnterSound();
        AudioSystem::getInstance().stopMenuMusic();
        AudioSystem::getInstance().stopThunderMusic();
        this->state_machine->remove_state(true);
    }
}

void MenuState::update(float deltaTime) {

    AudioSystem::getInstance().updateMenuMusic();
    AudioSystem::getInstance().updateThunderMusic();

    // --- Animación Personaje ---
    charTimer += deltaTime;
    if (charTimer >= charFrameTime) {
        charTimer = 0.0f;
        charFrame++;
        if (charFrame >= charMaxFrames) charFrame = 0;
    }
    
    // --- Lógica Relámpago ---
    if (!isFlashing) {
        lightningTimer -= deltaTime;
        if (lightningTimer <= 0) {
            isFlashing = true;
            flashIntensity = 1.0f;
            activeLightning = GetRandomValue(1, 2); // Elegir rayo 1 o 2
            
            lightningTimer = (float)GetRandomValue(20, 60) / 10.0f;
        }
    } else {
        float decaySpeed = 2.0f + (flashIntensity * 5.0f);
        flashIntensity -= deltaTime * decaySpeed;
        if (flashIntensity <= 0.0f) {
            flashIntensity = 0.0f;
            isFlashing = false;
            activeLightning = 0;
        }
    }
}

void MenuState::render() {
    BeginDrawing();
    ClearBackground(BLACK);
    
    int sw = GetScreenWidth();
    int sh = GetScreenHeight();
    
    // 1. Fondo "Normal" (Cover mode: llena pantalla sin deformar)
    if (bgTexture.id != 0) {
        float scaleX = (float)sw / bgTexture.width;
        float scaleY = (float)sh / bgTexture.height;
        float scale = (scaleX > scaleY) ? scaleX : scaleY;
        float newWidth = bgTexture.width * scale;
        float newHeight = bgTexture.height * scale;
        
        // Centrar la imagen
        float offsetX = (sw - newWidth) / 2.0f;
        float offsetY = (sh - newHeight) / 2.0f;
        
        Rectangle source = { 0.0f, 0.0f, (float)bgTexture.width, (float)bgTexture.height };
        Rectangle dest = { offsetX, offsetY, newWidth, newHeight };
        
        DrawTexturePro(bgTexture, source, dest, { 0, 0 }, 0.0f, WHITE);
    }
    // 2. Rayos
    if (isFlashing && activeLightning != 0) {
        Texture2D* lTex = (activeLightning == 1) ? &lightning1 : &lightning2;
        if (lTex->id != 0) {
            // Posicionar a los lados
            float xPos = (activeLightning == 1) ? 0.0f : (float)(sw - lTex->width);
            
            // Transparencia basada en intensidad
            Color lightningColor = WHITE;
            lightningColor.a = (unsigned char)(255 * flashIntensity);
            
            DrawTextureEx(*lTex, { xPos, 0.0f }, 0.0f, 1.0f, lightningColor);
        }
    }

    // 3. Efecto de "Iluminación" (Flash)
    // Dibujamos un velo blanco sobre el fondo y los rayos cuando hay flash
    if (isFlashing) {
        // Intensidad máxima del flash (0.0 a 0.5 para no dejarlo todo blanco puro)
        float alpha = flashIntensity * 0.5f; 
        DrawRectangle(0, 0, sw, sh, ColorAlpha(WHITE, alpha));
    }
    
    // 4. Logo (Arriba centro)
    if (brandTexture.id != 0) {
        float scale = 1.09f; 
        DrawTextureEx(brandTexture, 
            { (sw - brandTexture.width * scale) / 2.0f, 100.0f }, 
            0.0f, scale, WHITE);
    }
    
    // 5. Botones
    float btnScale = 0.9f;
    
    // Calculamos dimensiones escaladas
    float btnStartW = btnStart.width * btnScale;
    float btnStartH = btnStart.height * btnScale;
    float btnExitW = btnExit.width * btnScale; // Asumiendo mismo tamaño aprox
    float btnExitH = btnExit.height * btnScale;

    float btnX = (sw - btnStartW) / 2.0f;
    float btnStartY = sh / 2.7f; // Posición vertical inicial
    float btnExitY = btnStartY + btnStartH + 20.0f; // Espacio entre botones
    
    // Dibujar botones
    if (btnStart.id != 0) DrawTextureEx(btnStart, { btnX, btnStartY }, 0.0f, btnScale, WHITE);
    if (btnExit.id != 0) DrawTextureEx(btnExit, { btnX, btnExitY }, 0.0f, btnScale, WHITE);
    
    // Dibujar texto sobre los botones
    const char* startText = _("INICIAR");
    const char* exitText = _("SALIR");
    int textSize = 28;
    
    // Centrar texto en el botón de Start
    int startTextWidth = MeasureText(startText, textSize);
    float startTextX = btnX + (btnStartW - startTextWidth) / 2.0f;
    float startTextY = btnStartY + (btnStartH - textSize) / 2.0f + 5.0f;
    DrawText(startText, startTextX, startTextY, textSize, WHITE);
    
    // Centrar texto en el botón de Exit
    int exitTextWidth = MeasureText(exitText, textSize);
    float exitTextX = btnX + (btnExitW - exitTextWidth) / 2.0f;
    float exitTextY = btnExitY + (btnExitH - textSize) / 2.0f + 5.0f;
    DrawText(exitText, exitTextX, exitTextY, textSize, WHITE);
    
    // 6. Selector (Calavera)
    if (selector.id != 0) {
        float selScale = 0.85f; 
        float selW = selector.width * selScale;
        float selH = selector.height * selScale;
        
        // Centrar horizontalmente respecto al botón
        float selX = btnX + (btnStartW - selW) / 2.0f;
        
        float targetBtnY = (selectedOption == 0) ? btnStartY : btnExitY;
        
        // Posicionar ENCIMA del botón (restamos la altura del selector)
        // Puedes ajustar el "- 5.0f" para separarlo más o menos
        float selY = targetBtnY - selH + 15.0f; 
        
        DrawTextureEx(selector, { selX, selY }, 0.0f, selScale, WHITE);
    }
    
    // 7. Personaje Animado (Abajo)
    if (charSprite.id != 0) {
        int cols = 6;
        int rows = 6; 
        float fw = (float)charSprite.width / cols;
        float fh = (float)charSprite.height / rows;
        
        Rectangle source = { 
            charFrame * fw, 
            5 * fh, 
            fw, 
            fh 
        };
        
        float scale = 2.0f;
        
        // --- CONTROL DE POSICIÓN ---
        // Modifica estos valores para mover al personaje
        float posX = (sw - fw * scale) / 9.0f; // Centrado horizontalmente
        float posY = sh - fh * scale - 122.0f;  // 122 píxeles desde abajo
        // ---------------------------
        
        Rectangle dest = { 
            posX, 
            posY, 
            fw * scale, 
            fh * scale 
        };
        
        DrawTexturePro(charSprite, source, dest, { 0, 0 }, 0.0f, WHITE);
    }
    
    EndDrawing();
}