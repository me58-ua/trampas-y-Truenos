#pragma once

#include <entt.hpp>

#define RL_NO_WIN32
#define WIN32_LEAN_AND_MEAN
#include <raylib.h>

#include "../Components/PowerUp.hpp"
#include "../Components/Transform.hpp"
#include "../Components/Gameplay.hpp"
#include "AudioSystem.hpp"

// Sistema que detecta colisiones entre jugador y power-ups, aplica efectos y destruye el power up
class PowerUpSystem {
public:
    PowerUpSystem() = default;

    void update(entt::registry& registry) {
        auto powerupView = registry.view<PowerUp, Position, Size>();
        auto playerView = registry.view<Player, Position, Size>();
        if (playerView.begin() == playerView.end()) return;

        auto player = *playerView.begin();
        auto& pPos = registry.get<Position>(player);
        auto& pSize = registry.get<Size>(player);
        Rectangle playerRect = { pPos.x, pPos.y, pSize.width, pSize.height };

        // Iterar sobre power-ups
        for (auto puEntity : powerupView) {
            if (!registry.valid(puEntity)) continue;

            auto& puPos = registry.get<Position>(puEntity);
            auto& puSize = registry.get<Size>(puEntity);
            Rectangle puRect = { puPos.x, puPos.y, puSize.width, puSize.height };

            if (CheckCollisionRecs(playerRect, puRect)) {
                auto& powerUp = registry.get<PowerUp>(puEntity);
                applyPowerUp(registry, player, powerUp);
                // se distruye el power up al cogerlo
                if (registry.valid(puEntity)) registry.destroy(puEntity);
            }
        }
    }

    void updateShields(entt::registry& registry, float deltaTime) {
        auto shieldView = registry.view<Shield>();
        for (auto entity : shieldView) {
            auto& shield = shieldView.get<Shield>(entity);
            shield.remaining -= deltaTime;
            
            if (shield.remaining <= 0.0f) {
                registry.remove<Shield>(entity);
            }
        }
    }

private:
    void applyPowerUp(entt::registry& registry, entt::entity player, const PowerUp& powerUp) {
        switch (powerUp.type) {
            case PowerUpType::TimeBonus: {
                // Incrementar el gameTimer
                auto view = registry.view<GameTimer>();
                for (auto e : view) {
                    auto &gt = registry.get<GameTimer>(e);
                    gt.remaining += powerUp.value;
                    gt.added += powerUp.value;
                }
                // Reproducir sonido de power-up tiempo
                AudioSystem::getInstance().playPowerUpTime();
                break;
            }
            case PowerUpType::ExtraLife: {
                // gana una vida solo si tiene menos de 5
                const int MAX_LIVES = 5;
                int add = static_cast<int>(std::max(1.0f, powerUp.value));
                if (registry.all_of<Lives>(player)) {
                    auto &l = registry.get<Lives>(player);
                    if (l.value < MAX_LIVES) {
                        l.value = std::min(MAX_LIVES, l.value + add);
                    }
                } else {
                    registry.emplace<Lives>(player, std::min(MAX_LIVES, add));
                }
                // Reproducir sonido de power-up extra vida
                AudioSystem::getInstance().playPowerUpExtraLive();
                break;
            }
            case PowerUpType::Shield: {
                if (registry.all_of<Shield>(player)) {
                    // Si ya tiene escudo, resetear el tiempo
                    registry.get<Shield>(player).remaining = powerUp.duration;
                } else {
                    // Añadir componente Shield
                    registry.emplace<Shield>(player, powerUp.duration);
                }
                // Reproducir sonido de invencibilidad
                AudioSystem::getInstance().playPowerUpInvincible();
                break;
            }
            case PowerUpType::ScoreMultiplier: {
                // Aplicar multiplicador de puntuación: si ya existe, resetear tiempo; si no, añadir
                if (registry.all_of<ScoreMultiplier>(player)) {
                    registry.get<ScoreMultiplier>(player).remaining = powerUp.duration;
                } else {
                    registry.emplace<ScoreMultiplier>(player, powerUp.duration, powerUp.value);
                }
                // Reproducir sonido de power-up genérico
                AudioSystem::getInstance().playPowerUpPoints();
                break;
            }
            default:
                break;
        }
    }
};
