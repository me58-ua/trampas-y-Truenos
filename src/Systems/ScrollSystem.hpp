#pragma once

#include <entt.hpp>

#include "../Components/Transform.hpp"
#include "../Components/Gameplay.hpp"
#include "../Components/Physics.hpp"

// Sistema que aplica scroll vertical a entidades marcadas
class ScrollSystem {
public:
    ScrollSystem() = default;
    
    void update(entt::registry& registry, float deltaTime) {
        // Obtener el multiplicador de velocidad del juego
        float speedMultiplier = 1.0f;
        auto gameSpeedView = registry.view<GameSpeed>();
        for (auto entity : gameSpeedView) {
            auto& gameSpeed = gameSpeedView.get<GameSpeed>(entity);
            speedMultiplier = gameSpeed.multiplier;
            break; // Solo debe haber uno
        }
        
        // Actualizar posición de bloques con scroll
        auto blockView = registry.view<Position, ScrollableY>();
        
        for (auto entity : blockView) {
            auto& pos = blockView.get<Position>(entity);
            auto& scroll = blockView.get<ScrollableY>(entity);
            
            // Aplicar scroll con multiplicador de velocidad
            pos.y += scroll.speed * speedMultiplier * deltaTime;
        }
        
        // Aplicar scroll al jugador SI está en el suelo
        auto playerView = registry.view<Player, Position, OnGround, ScrollableY>();
        
        for (auto entity : playerView) {
            auto& pos = playerView.get<Position>(entity);
            auto& onGround = playerView.get<OnGround>(entity);
            auto& scroll = playerView.get<ScrollableY>(entity);
            
            if (onGround.value) {
                // Aplicar scroll con multiplicador de velocidad
                pos.y += scroll.speed * speedMultiplier * deltaTime;
            }
        }
        
        // Actualizar bounds de enemigos (para que se muevan con su bloque)
        auto enemyView = registry.view<Enemy, ScrollableY>();

        for (auto entity : enemyView) {
            auto& enemy = enemyView.get<Enemy>(entity);
            auto& scroll = enemyView.get<ScrollableY>(entity);

            // Aplicar scroll con multiplicador de velocidad
            enemy.platformBounds.y += scroll.speed * speedMultiplier * deltaTime;
        }
    }
};
