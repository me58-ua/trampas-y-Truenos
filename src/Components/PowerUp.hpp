#pragma once

#include <ostream>

// Componentes para power-ups
// Siguiendo el estilo del proyecto: comentarios en español, valores por defecto

enum class PowerUpType {
    TimeBonus,  // Añade segundos al temporizador del juego
    ExtraLife,  // Añade una vida al jugador
    Shield,     // Protege al jugador durante una duración
    ScoreMultiplier // Multiplica la puntuación temporalmente
};

// Operator<< para Boost.Test
inline std::ostream& operator<<(std::ostream& os, PowerUpType type) {
    switch(type) {
        case PowerUpType::TimeBonus: return os << "TimeBonus";
        case PowerUpType::ExtraLife: return os << "ExtraLife";
        case PowerUpType::Shield: return os << "Shield";
        case PowerUpType::ScoreMultiplier: return os << "ScoreMultiplier";
        default: return os << "Unknown";
    }
}

struct PowerUp {
    PowerUpType type = PowerUpType::TimeBonus;
    float value = 10.0f;    // Para TimeBonus: añade 10 seg al tiempo
    float duration = 5.0f;  // duracion del power up Shield
    int renderId = -1;      // Hint para el renderer
    PowerUp() = default;
    PowerUp(PowerUpType t, float v, float d = 0.0f)
        : type(t), value(v), duration(d), renderId(-1) {}
};
