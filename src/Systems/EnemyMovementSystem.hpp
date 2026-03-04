#pragma once

#include <entt.hpp>

extern "C" {
    #include <raylib.h>
}

#include "../Components/Transform.hpp"
#include "../Components/Gameplay.hpp"

// Sistema que mueve enemigos horizontalmente dentro de sus bloques
class EnemyMovementSystem {
public:
    EnemyMovementSystem() = default;
    
    void update(entt::registry& registry, float deltaTime) {
        // Obtener el multiplicador de velocidad del juego
        float speedMultiplier = 1.0f;
        auto gameSpeedView = registry.view<GameSpeed>();
        for (auto entity : gameSpeedView) {
            auto& gameSpeed = gameSpeedView.get<GameSpeed>(entity);
            speedMultiplier = gameSpeed.multiplier;
            break; // Solo debe haber uno
        }
        
        auto view = registry.view<Enemy, Position, RenderCircle>();
        
        for (auto entity : view) {
            auto& enemy = view.get<Enemy>(entity);
            auto& pos = view.get<Position>(entity);
            auto& circle = view.get<RenderCircle>(entity);
            
            // Mover horizontalmente con multiplicador de velocidad
            float effectiveSpeed = enemy.velocityX * speedMultiplier;
            pos.x += effectiveSpeed * deltaTime;
            
            // Verificar límites de la plataforma y rebotar
            if (pos.x - circle.radius <= enemy.platformBounds.x) {
                pos.x = enemy.platformBounds.x + circle.radius;
                enemy.velocityX = -enemy.velocityX;
            }
            else if (pos.x + circle.radius >= enemy.platformBounds.x + enemy.platformBounds.width) {
                pos.x = enemy.platformBounds.x + enemy.platformBounds.width - circle.radius;
                enemy.velocityX = -enemy.velocityX;
            }
        }
    }
};
