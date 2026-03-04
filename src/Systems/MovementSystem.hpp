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
        auto view = registry.view<Enemy, Position, RenderCircle>();
        
        for (auto entity : view) {
            auto& enemy = view.get<Enemy>(entity);
            auto& pos = view.get<Position>(entity);
            auto& circle = view.get<RenderCircle>(entity);
            
            // Mover horizontalmente
            pos.x += enemy.velocityX * deltaTime;
            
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
