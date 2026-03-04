#pragma once

#include <entt.hpp>

extern "C" {
    #include <raylib.h>
}

#include "../Components/Transform.hpp"
#include "../Components/Physics.hpp"

// Sistema que aplica física (gravedad y movimiento)
class PhysicsSystem {
public:
    PhysicsSystem() = default;
    
    void update(entt::registry& registry, float deltaTime) {
        //actualizar escudos
        auto shieldView = registry.view<Shield>();
        for (auto entity : shieldView) {
            auto& shield = shieldView.get<Shield>(entity);
            shield.remaining -= deltaTime;
            
            if (shield.remaining <= 0.0f) {
                registry.remove<Shield>(entity);
            }
        }
        // ===== APLICAR GRAVEDAD =====
        // Solo a entidades que NO están en el suelo
        auto gravityView = registry.view<Velocity, Gravity, OnGround>();
        
        for (auto entity : gravityView) {
            auto& vel = gravityView.get<Velocity>(entity);
            auto& gravity = gravityView.get<Gravity>(entity);
            auto& onGround = gravityView.get<OnGround>(entity);
            
            // Solo aplicar gravedad si no está en el suelo
            if (!onGround.value) {
                vel.y += gravity.value * deltaTime;
            }
            else {
                // Mantener velocidad Y en 0 mientras está en el suelo
                vel.y = 0.0f;
            }
        }
        
        // ===== APLICAR VELOCIDAD A POSICIÓN =====
        auto movementView = registry.view<Position, Velocity>();
        
        for (auto entity : movementView) {
            auto& pos = movementView.get<Position>(entity);
            auto& vel = movementView.get<Velocity>(entity);
            
            pos.x += vel.x;
            pos.y += vel.y * deltaTime;
        }
        
        // ===== LIMITAR MOVIMIENTO EN PANTALLA (solo jugador) =====
        auto playerView = registry.view<Player, Position, Size>();
        
        for (auto entity : playerView) {
            auto& pos = playerView.get<Position>(entity);
            auto& size = playerView.get<Size>(entity);
            
            int screenWidth = GetScreenWidth();
            
            // Limitar horizontalmente
            if (pos.x < 0) {
                pos.x = 0;
            }
            if (pos.x + size.width > screenWidth) {
                pos.x = screenWidth - size.width;
            }
        }
    }
};
