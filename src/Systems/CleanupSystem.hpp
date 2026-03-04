#pragma once

#include <entt.hpp>

extern "C" {
    #include <raylib.h>
}

#include "../Components/Transform.hpp"
#include "../Components/Gameplay.hpp"
#include "../Components/Rendering.hpp"

// Sistema que elimina entidades fuera de pantalla
class CleanupSystem {
public:
    CleanupSystem() = default;
    
    void update(entt::registry& registry, int screenHeight) {
        // Eliminar bloques fuera de pantalla (abajo)
        auto blockView = registry.view<Block, Position, Size>();
        for (auto entity : blockView) {
            auto& pos = blockView.get<Position>(entity);
            auto& size = blockView.get<Size>(entity);
            
            // Si el bloque está completamente debajo de la pantalla
            if (pos.y > screenHeight + 50) {
                registry.destroy(entity);
            }
        }
        
        // Eliminar enemigos fuera de pantalla
        auto enemyView = registry.view<Enemy, Position, RenderCircle>();
        for (auto entity : enemyView) {
            auto& pos = enemyView.get<Position>(entity);
            auto& circle = enemyView.get<RenderCircle>(entity);
            
            if (pos.y - circle.radius > screenHeight + 50) {
                registry.destroy(entity);
            }
        }
    }
};
