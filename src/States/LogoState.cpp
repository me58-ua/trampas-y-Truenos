#include "LogoState.hpp"
#include "MenuState.hpp"
#include "../Systems/InputSystem.hpp"
#include "../Systems/AudioSystem.hpp"
#include "../i18n.hpp"
#include <cmath>

LogoState::LogoState() : stateTimer(0.0f) {
    // Inicialización de texturas
    bgTexture = { 0 };
    logoTexture = { 0 };
    devTexture = { 0 };

    // Inicialización de opacidades (todo empieza invisible)
    bgAlpha = 0.0f;
    devAlpha = 0.0f;
    logoAlpha = 0.0f;
    textAlpha = 0.0f;
    
    // Inicialización del relámpago
    lightningTimer = 1.0f;
    isFlashing = false;
    flashIntensity = 0.0f;
    
    // Inicialización del pulso del texto
    pulseTimer = 0.0f;
    
    // No se puede transicionar hasta que aparezca el texto
    canTransition = false;
}

LogoState::~LogoState() {
    UnloadTexture(bgTexture);
    UnloadTexture(logoTexture);
    UnloadTexture(devTexture);
}

void LogoState::init() {
    bgTexture = LoadTexture("assets/sprites/bg_sky_alone.png");
    logoTexture = LoadTexture("assets/sprites/brand_logo_tyt.png");
    devTexture = LoadTexture("assets/sprites/brand_dev.png");
    
    // Iniciar música ambiente
    AudioSystem::getInstance().playLogoMusic();
}

void LogoState::handleInput() {
    // Solo permitir transición cuando el texto esté visible
    if (canTransition && InputSystem::isAnyPressed()) {
        AudioSystem::getInstance().stopLogoMusic();
        AudioSystem::getInstance().playEnterSound();
        this->state_machine->add_state(std::make_unique<MenuState>(), true);
    }
}

void LogoState::update(float deltaTime) {
    stateTimer += deltaTime;
    pulseTimer += deltaTime;
    
    // Actualizar música
    AudioSystem::getInstance().updateLogoMusic();
    
    // ===== ANIMACIONES DE FADE-IN =====

    // 0.0 - 1.0s: Fade-in del logo del desarrollador (PRIMERO)
    if (stateTimer >= 0.0f && stateTimer <= 1.0f) {
        devAlpha = stateTimer / 1.0f; // 0 a 1 en 1 segundo
    } else if (stateTimer > 1.0f) {
        devAlpha = 1.0f;
    }

    // 1.0 - 4.0s: Fade-in del fondo
    if (stateTimer >= 1.0f && stateTimer <= 4.0f) {
        bgAlpha = (stateTimer - 1.0f) / 3.0f; // 0 a 1 en 3 segundos
    } else if (stateTimer > 4.0f) {
        bgAlpha = 1.0f;
    }

    // 4.0 - 9.0s: Fade-in del logo del juego
    if (stateTimer >= 4.0f && stateTimer <= 9.0f) {
        logoAlpha = (stateTimer - 4.0f) / 5.0f; // 0 a 1 en 5 segundos
    } else if (stateTimer > 9.0f) {
        logoAlpha = 1.0f;
    }

    // 9.0s+: Mostrar texto con efecto de latido
    if (stateTimer >= 9.0f) {
        canTransition = true;
        textAlpha = 0.3f + 0.7f * (0.5f + 0.5f * sinf(pulseTimer * 2.0f));
    }
    
    // ===== LÓGICA DEL RELÁMPAGO =====
    // Solo activar relámpagos después de que el fondo sea visible
    if (bgAlpha >= 1.0f) {
        if (!isFlashing) {
            lightningTimer -= deltaTime;
            if (lightningTimer <= 0) {
                isFlashing = true;
                flashIntensity = 1.0f;
                lightningTimer = (float)GetRandomValue(20, 50) / 10.0f;
                
                // 30% de probabilidad de doble rayo
                if (GetRandomValue(0, 100) < 30) {
                    lightningTimer = 0.15f;
                }
            }
        } else {
            float decaySpeed = 2.0f + (flashIntensity * 10.0f);
            flashIntensity -= deltaTime * decaySpeed;
            
            if (flashIntensity <= 0.0f) {
                flashIntensity = 0.0f;
                isFlashing = false;
            }
        }
    }
}

void LogoState::render() {
    BeginDrawing();
    ClearBackground(BLACK);
    
    int sw = GetScreenWidth();
    int sh = GetScreenHeight();
    
    // ===== FONDO CON EFECTO DE RELÁMPAGO =====
    if (bgTexture.id != 0 && bgAlpha > 0.0f) {
        Rectangle source = { 0.0f, 0.0f, (float)bgTexture.width, (float)bgTexture.height };
        Rectangle dest = { 0.0f, 0.0f, (float)sw, (float)sh };
        
        Color baseColor = { 37, 24, 109, 255 };
        Color finalColor;
        
        if (isFlashing) {
            Color flashColor = WHITE;
            finalColor.r = (unsigned char)(baseColor.r + (flashColor.r - baseColor.r) * flashIntensity);
            finalColor.g = (unsigned char)(baseColor.g + (flashColor.g - baseColor.g) * flashIntensity);
            finalColor.b = (unsigned char)(baseColor.b + (flashColor.b - baseColor.b) * flashIntensity);
            finalColor.a = (unsigned char)(255 * bgAlpha);
        } else {
            finalColor = baseColor;
            finalColor.a = (unsigned char)(255 * bgAlpha);
        }
        
        DrawTexturePro(bgTexture, source, dest, { 0, 0 }, 0.0f, finalColor);
    }
    
    // ===== LOGO DEL JUEGO (brand_logo_tyt) =====
    if (logoTexture.id != 0 && logoAlpha > 0.0f) {
        float scale = 0.32f;
        float logoW = logoTexture.width * scale;
        float logoH = logoTexture.height * scale;
        
        Color logoColor = WHITE;
        logoColor.a = (unsigned char)(255 * logoAlpha);
        
        DrawTextureEx(logoTexture, 
            { (sw - logoW) / 2.0f, (sh - logoH) / 3.0f }, 
            0.0f, scale, logoColor);
    }
    
    // ===== LOGO DEL DESARROLLADOR (brand_dev) =====
    if (devTexture.id != 0 && devAlpha > 0.0f) {
        float scale = 0.9f;
        float devW = devTexture.width * scale;
        float devH = devTexture.height * scale;
        
        Color devColor = WHITE;
        devColor.a = (unsigned char)(255 * devAlpha);
        
        DrawTextureEx(devTexture, 
            { (sw - devW) / 2.0f, sh * 0.85f - (devH / 2.0f) }, 
            0.0f, scale, devColor);
    }
    
    // ===== TEXTO "PRESIONA CUALQUIER TECLA" =====
    // Posicionado entre el logo del juego (arriba) y el logo del desarrollador (abajo)
    if (canTransition && textAlpha > 0.0f) {
        const char* text = _("PRESIONA CUALQUIER TECLA");
        int fontSize = 20;
        int textWidth = MeasureText(text, fontSize);
        
        Color textColor = WHITE;
        textColor.a = (unsigned char)(255 * textAlpha);
        
        // Centrado verticalmente en el medio de la pantalla
        int textY = sh / 2 + 100; // Ajusta este valor para moverlo más arriba o abajo
        
        DrawText(text, (sw - textWidth) / 2, textY, fontSize, textColor);
    }
    
    EndDrawing();
}