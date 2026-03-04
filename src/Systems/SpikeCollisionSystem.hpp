#pragma once

#include <entt.hpp>
#include "../Components/Transform.hpp"
#include "../Components/Physics.hpp"
#include "../Components/Collision.hpp"
#include "../Components/Gameplay.hpp"
#include "DamageUtils.hpp"

extern "C" {
    #include <raylib.h>
}

/**
 * Sistema de colisión entre jugador y spikes
 * Maneja:
 * - Colisión sólida lateral (sin daño)
 * - Colisión vertical desde arriba/abajo (con daño)
 */
class SpikeCollisionSystem {
public:
    SpikeCollisionSystem() = default;

    void update(entt::registry& registry, float /*deltaTime*/) {
        // Obtener jugador
        auto playerView = registry.view<Player, Position, Size, Velocity>();
        if (playerView.begin() == playerView.end()) return;

        auto playerEntity = *playerView.begin();
        auto& playerPos = registry.get<Position>(playerEntity);
        auto& playerSize = registry.get<Size>(playerEntity);
        auto& playerVel = registry.get<Velocity>(playerEntity);

        // Verificar invulnerabilidad
        if (registry.all_of<Invulnerable>(playerEntity)) {
            auto& invul = registry.get<Invulnerable>(playerEntity);
            if (invul.remaining > 0.0f) {
                return; // No procesar colisiones si es invulnerable
            }
        }

        Rectangle playerRect = {playerPos.x, playerPos.y, playerSize.width, playerSize.height};

        // Verificar colisiones con todos los spikes
        auto spikeView = registry.view<Spike, Position, Size>();
        for (auto spikeEntity : spikeView) {
            auto& spike = registry.get<Spike>(spikeEntity);
            auto& spikePos = registry.get<Position>(spikeEntity);
            auto& spikeSize = registry.get<Size>(spikeEntity);

            Rectangle spikeRect = {spikePos.x, spikePos.y, spikeSize.width, spikeSize.height};

            if (CheckCollisionRecs(playerRect, spikeRect)) {
                // Determinar tipo de colisión
                bool isDamaging = false;

                if (spike.isTop) {
                    // Spike apunta hacia arriba: daña si jugador cae desde arriba
                    if (playerVel.y > 0 && playerPos.y < spikePos.y) {
                        isDamaging = true;
                    }
                } else {
                    // Spike apunta hacia abajo: daña si jugador salta desde abajo
                    if (playerVel.y < 0 && playerPos.y > spikePos.y) {
                        isDamaging = true;
                    }
                }

                if (isDamaging) {
                    // Aplicar daño usando DamageUtils
                    DamageUtils::applyDamageToPlayer(registry, playerEntity, spikeEntity, 1);
                    return; // Salir después de aplicar daño
                } else {
                    // Colisión sólida lateral (bloquear movimiento sin daño)
                    resolveSolidCollision(registry, playerEntity, playerPos, playerSize, playerVel, 
                                        spikePos, spikeSize);
                }
            }
        }
    }

private:
    void resolveSolidCollision(entt::registry& registry, entt::entity playerEntity,
                              Position& playerPos, Size& playerSize, Velocity& playerVel,
                              const Position& spikePos, const Size& spikeSize) {
        // Calcular overlaps desde cada lado
        float overlapLeft = (playerPos.x + playerSize.width) - spikePos.x;
        float overlapRight = (spikePos.x + spikeSize.width) - playerPos.x;
        float overlapTop = (playerPos.y + playerSize.height) - spikePos.y;
        float overlapBottom = (spikePos.y + spikeSize.height) - playerPos.y;

        // Encontrar el overlap mínimo para resolver
        float minOverlap = overlapLeft;
        int side = 0; // 0=izq, 1=der, 2=arriba, 3=abajo

        if (overlapRight < minOverlap) { minOverlap = overlapRight; side = 1; }
        if (overlapTop < minOverlap) { minOverlap = overlapTop; side = 2; }
        if (overlapBottom < minOverlap) { minOverlap = overlapBottom; side = 3; }

        // Resolver colisión según el lado
        switch (side) {
            case 0: // Colisión desde la izquierda
                playerPos.x -= overlapLeft;
                if (playerVel.x > 0) playerVel.x = 0;
                break;
            case 1: // Colisión desde la derecha
                playerPos.x += overlapRight;
                if (playerVel.x < 0) playerVel.x = 0;
                break;
            case 2: // Colisión desde arriba (jugador cae sobre spike lateralmente)
                playerPos.y -= overlapTop;
                if (playerVel.y > 0) playerVel.y = 0;
                // Marcar que está en el suelo
                if (!registry.all_of<OnGround>(playerEntity)) {
                    registry.emplace<OnGround>(playerEntity);
                }
                break;
            case 3: // Colisión desde abajo
                playerPos.y += overlapBottom;
                if (playerVel.y < 0) playerVel.y = 0;
                break;
        }
    }
};
