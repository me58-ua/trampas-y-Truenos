/**
 * @file TestTypes.hpp
 * @brief Definiciones mínimas de tipos para tests sin incluir Raylib
 * 
 * Este header proporciona las definiciones básicas necesarias para los tests
 * sin incluir raylib.h, evitando conflictos con Boost.Test en Windows.
 */

#ifndef TEST_TYPES_HPP
#define TEST_TYPES_HPP

#ifdef _WIN32
    #ifndef NOGDI
        #define NOGDI
    #endif
    #ifndef NOMINMAX
        #define NOMINMAX
    #endif
    #ifndef WIN32_LEAN_AND_MEAN
        #define WIN32_LEAN_AND_MEAN
    #endif
#endif

// Prevenir que raylib.h se incluya después de este header
#ifndef RAYLIB_H
#define RAYLIB_H

// ============================================================================
// Tipos básicos de Raylib necesarios para componentes
// ============================================================================

typedef struct Vector2 {
    float x;
    float y;
} Vector2;

typedef struct Rectangle {
    float x;
    float y;
    float width;
    float height;
} Rectangle;

typedef struct Color {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
} Color;

typedef struct Texture2D {
    unsigned int id;
    int width;
    int height;
    int mipmaps;
    int format;
} Texture2D;

typedef struct Sound {
    void* stream;
    unsigned int frameCount;
} Sound;

typedef struct Music {
    void* stream;
    unsigned int frameCount;
    bool looping;
    int ctxType;
    void* ctxData;
} Music;

// ============================================================================
// Constantes de color de Raylib
// ============================================================================
#define CLITERAL(type) (type)
static const Color WHITE = CLITERAL(Color){ 255, 255, 255, 255 };
static const Color RED = CLITERAL(Color){ 230, 41, 55, 255 };
static const Color GREEN = CLITERAL(Color){ 0, 228, 48, 255 };
static const Color BLUE = CLITERAL(Color){ 0, 121, 241, 255 };
static const Color YELLOW = CLITERAL(Color){ 253, 249, 0, 255 };
static const Color GOLD = CLITERAL(Color){ 255, 203, 0, 255 };
static const Color PINK = CLITERAL(Color){ 255, 109, 194, 255 };
static const Color PURPLE = CLITERAL(Color){ 200, 122, 255, 255 };

// ============================================================================
// Implementación REAL de funciones de colisión (misma lógica que Raylib)
// ============================================================================

/**
 * @brief Verifica colisión entre dos rectángulos
 * 
 * Esta es la misma implementación que usa Raylib internamente.
 * Permite tests reales de colisión sin depender de raylib.h
 */
inline bool CheckCollisionRecs(Rectangle rec1, Rectangle rec2) {
    return (rec1.x < rec2.x + rec2.width && 
            rec1.x + rec1.width > rec2.x &&
            rec1.y < rec2.y + rec2.height && 
            rec1.y + rec1.height > rec2.y);
}

// ============================================================================
// Stubs de funciones de audio (no-op para tests)
// ============================================================================
inline void InitAudioDevice() {}
inline void CloseAudioDevice() {}
inline Sound LoadSound(const char*) { return Sound{}; }
inline void UnloadSound(Sound) {}
inline Music LoadMusicStream(const char*) { return Music{}; }
inline void UnloadMusicStream(Music) {}
inline void PlaySound(Sound) {}
inline void PlayMusicStream(Music) {}
inline void UpdateMusicStream(Music) {}
inline void StopMusicStream(Music) {}
inline void PauseMusicStream(Music) {}
inline void ResumeMusicStream(Music) {}
inline void SetMusicVolume(Music, float) {}
inline bool IsMusicStreamPlaying(Music) { return false; }

#endif // RAYLIB_H
#endif // TEST_TYPES_HPP