#pragma once

#include <entt.hpp>

extern "C" {
    #include <raylib.h>
}

#include "../Components/Transform.hpp"
#include "../Components/Gameplay.hpp"
#include "../Components/Rendering.hpp"
#include "DamageUtils.hpp"
#include "AudioSystem.hpp"

// Sistema que detecta colisiones entre jugador y enemigos
class PlayerEnemyCollisionSystem {
public:
    PlayerEnemyCollisionSystem() = default;
    
    // Actualiza colisiones y maneja el daño al jugador
    void update(entt::registry& registry, float deltaTime) {
        // Obtener el jugador
        auto playerView = registry.view<Player, Position, Size>();
        
        if (playerView.begin() == playerView.end()) {
            return; // No hay jugador
        }
        
        auto playerEntity = *playerView.begin();
        auto& playerPos = registry.get<Position>(playerEntity);
        auto& playerSize = registry.get<Size>(playerEntity);
        
        // Verificar si el jugador tiene invulnerabilidad activa
        bool isInvulnerable = false;
        if (registry.all_of<Invulnerable>(playerEntity)) {
            auto& invuln = registry.get<Invulnerable>(playerEntity);
            invuln.remaining -= deltaTime;
            
            if (invuln.remaining > 0.0f) {
                isInvulnerable = true;
            } else {
                // Remover componente cuando expira
                registry.remove<Invulnerable>(playerEntity);
            }
        }
        
        // Si es invulnerable, no procesar colisiones
        if (isInvulnerable) {
            return;
        }
        
        Rectangle playerRect = {
            playerPos.x,
            playerPos.y,
            playerSize.width,
            playerSize.height
        };
        
        // Verificar colisión con todos los enemigos
        auto enemyView = registry.view<Enemy, Position, RenderCircle>();
        
        for (auto enemyEntity : enemyView) {
            auto& enemyPos = enemyView.get<Position>(enemyEntity);
            auto& enemyCircle = enemyView.get<RenderCircle>(enemyEntity);
            
            Vector2 enemyVector = {enemyPos.x, enemyPos.y};
            
            // Colisión círculo vs rectángulo
            if (CheckCollisionCircleRec(enemyVector, enemyCircle.radius, playerRect)) {
                // ¡Colisión detectada!
                handleCollision(registry, playerEntity, enemyEntity);
            }
        }
    }
    
private:
    void handleCollision(entt::registry& registry, entt::entity player, entt::entity enemy) {
        // Usar DamageUtils para aplicar daño de forma consistente
        // DamageUtils ya maneja: escudo, vidas, destrucción del enemigo, invulnerabilidad
        DamageUtils::applyDamageToPlayer(registry, player, enemy, 1);
        
        // Reproducir sonido de colisión negativa
        AudioSystem::getInstance().playCollisionNegative();
    }
};
