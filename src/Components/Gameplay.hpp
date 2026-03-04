#pragma once

#include <ostream>

#define RL_NO_WIN32
#define WIN32_LEAN_AND_MEAN
#include <raylib.h>

// Componentes de gameplay específicos del juego

// Constantes de spawn
constexpr int SPIKE_SPAWN_CHANCE = 50;      // Probabilidad de spawn de spike en bloques (%)
constexpr float SPIKE_WIDTH_RATIO = 0.4f;   // Ratio del ancho del bloque que ocupa el spike

// Tag para identificar al jugador
struct Player {};

// Componente de bloque/plataforma
struct Block {
    int id = 0;           // ID único del bloque
    bool active = true;   // Si está activo
    
    Block() = default;
    explicit Block(int blockId) : id(blockId), active(true) {}
};

// Tipo de segmento dentro de una plataforma (para futuros sprites)
enum class SegmentType {
    Left,
    Middle,
    Right
};

// Operator<< para Boost.Test
inline std::ostream& operator<<(std::ostream& os, SegmentType type) {
    switch(type) {
        case SegmentType::Left: return os << "Left";
        case SegmentType::Middle: return os << "Middle";
        case SegmentType::Right: return os << "Right";
        default: return os << "Unknown";
    }
}

struct BlockSegment {
    SegmentType type = SegmentType::Middle;
    BlockSegment() = default;
    explicit BlockSegment(SegmentType t) : type(t) {}
};

// Component to identify which platform a block belongs to
struct Platform {
    int id = 0;
    Platform() = default;
    explicit Platform(int i) : id(i) {}
};

// Componente de enemigo
struct Enemy {
    float velocityX = 24.0f;      // Velocidad horizontal del enemigo
    Rectangle platformBounds = {0, 0, 0, 0}; // Límites de la plataforma donde se mueve
    
    Enemy() = default;
    Enemy(float velX, const Rectangle& bounds) 
        : velocityX(velX), platformBounds(bounds) {}
};

// Componente para marcar bloques ya procesados (spawned enemies)
struct EnemyProcessed {};

// Componente de scroll vertical
struct ScrollableY {
    float speed = 100.0f; // Velocidad de scroll (desde tu BlockManager)
    
    ScrollableY() = default;
    explicit ScrollableY(float s) : speed(s) {}
};

// Componente de timer del juego
struct GameTimer {
    float remaining = 30.0f; // Tiempo restante en segundos
    float initial = 30.0f;   // Valor inicial cuando comienza la partida
    float added = 0.0f;      // Tiempo adicional recibido por power-ups

    GameTimer() = default;
    explicit GameTimer(float time) : remaining(time), initial(time), added(0.0f) {}
};

// Componente de puntuación
struct Score {
    int value = 0;
    
    Score() = default;
    explicit Score(int s) : value(s) {}
};

// Componente de vidas del jugador
struct Lives {
    int value = 3;
    Lives() = default;
    explicit Lives(int v) : value(v) {}
};

// Componente de escudo activo en el jugador
struct Shield {
    float remaining = 0.0f; // segundos restantes de escudo
    Shield() = default;
    explicit Shield(float r) : remaining(r) {}
};

// Componente de invulnerabilidad temporal después de recibir daño
struct Invulnerable {
    float remaining = 0.0f; // Tiempo restante de invulnerabilidad
    
    Invulnerable() = default;
    explicit Invulnerable(float r) : remaining(r) {}
};

// Componente de velocidad del juego (dificultad progresiva)
struct GameSpeed {
    float multiplier = 1.0f;           // Multiplicador de velocidad actual
    float baseMultiplier = 1.0f;       // Multiplicador base inicial
    float maxMultiplier = 3.0f;        // Multiplicador máximo permitido
    float increaseRate = 0.05f;        // Aumento del multiplicador por segundo (5% por segundo)
    float elapsedTime = 0.0f;          // Tiempo transcurrido desde el inicio

    GameSpeed() = default;
    GameSpeed(float base, float max, float rate)
        : multiplier(base), baseMultiplier(base), maxMultiplier(max),
          increaseRate(rate), elapsedTime(0.0f) {}
};

// Componente de trampa spike/pincho
struct Spike {
    bool isTop = true; // true = pinchos hacia arriba, false = pinchos hacia abajo
    
    Spike() = default;
    explicit Spike(bool top) : isTop(top) {}
};

// Componente para multiplicador de puntuación
struct ScoreMultiplier {
    float remaining = 0.0f; // segundos restantes
    float multiplier = 1.0f; // factor de multiplicación (e.g., 3.0)
    ScoreMultiplier() = default;
    ScoreMultiplier(float r, float m) : remaining(r), multiplier(m) {}
};
