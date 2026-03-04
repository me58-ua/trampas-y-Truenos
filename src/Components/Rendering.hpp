#pragma once

extern "C" {
    #include <raylib.h>
}

// Componentes para renderizado

struct RenderRect {
    Color color = WHITE;
    
    RenderRect() = default;
    explicit RenderRect(Color c) : color(c) {}
};

struct RenderCircle {
    float radius = 0.0f;
    Color color = WHITE;
    
    RenderCircle() = default;
    RenderCircle(float r, Color c) : radius(r), color(c) {}
};

struct Sprite {
    Texture2D texture;      // La textura cargada de Raylib
    int columns = 1;        // Total de columnas en el spritesheet
    int rows = 1;           // Total de filas en el spritesheet
    
    // Estado de la animación
    int currentFrame = 0;   // Frame actual (0 a maxFrames-1)
    int currentRow = 0;     // Fila actual de la animación
    int maxFrames = 1;      // Cuántos frames tiene la animación actual
    
    float frameTime = 0.1f; // Tiempo por frame (velocidad de animación)
    float timer = 0.0f;     // Acumulador de tiempo interno

    bool flipX = false; // true = mirar a la izquierda

    // --- Control de aterrizaje ---
    bool wasOnGround = true;    // Para detectar el impacto
    bool isLanding = false;     // Si estamos reproduciendo la animación de aterrizaje
    float landingTimer = 0.0f;  // Tiempo que lleva mostrándose el frame de aterrizaje
    // ------------------------------------   

    
    Sprite() = default;
    Sprite(Texture2D tex, int cols, int rows) 
        : texture(tex), columns(cols), rows(rows) {}
};