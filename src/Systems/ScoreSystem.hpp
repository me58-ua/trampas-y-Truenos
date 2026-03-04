#pragma once

#include <entt.hpp>
#include <unordered_map>

extern "C" {
    #include <raylib.h>
}

#include "../Components/Gameplay.hpp"

// Sistema encargado del cálculo del score basado en GameTimer
class ScoreSystem {
public:
    ScoreSystem() = default;

    // Actualiza el score por frame usando deltaTime. Aplica multiplicadores activos.
    void update(entt::registry &registry, float deltaTime) {
        const float baseRate = 10.0f; // puntos por segundo base

        // Determinar multiplicador activo a partir del jugador (si existe)
        float activeMultiplier = 1.0f;
        auto pview = registry.view<Player, ScoreMultiplier>();
        entt::entity player = entt::null;
        if (pview.begin() != pview.end()) {
            player = *pview.begin();
            auto &sm = registry.get<ScoreMultiplier>(player);
            activeMultiplier = sm.multiplier;

            // Decrementar tiempo del multiplicador y eliminar si expira
            sm.remaining -= deltaTime;
            if (sm.remaining <= 0.0f) {
                registry.remove<ScoreMultiplier>(player);
            }
        }

        auto view = registry.view<GameTimer, Score>();
        for (auto e : view) {
            auto &timer = view.get<GameTimer>(e);
            auto &score = view.get<Score>(e);

            // Inicializar acumulador si es la primera vez
            if (accumulators.find(e) == accumulators.end()) accumulators[e] = static_cast<float>(score.value);

            // Añadir puntos en base al tiempo real transcurrido multiplicado
            float inc = baseRate * activeMultiplier * deltaTime;
            accumulators[e] += inc;

            // Actualizar componente Score (truncando)
            int newScore = static_cast<int>(std::floor(accumulators[e]));
            if (newScore < 0) newScore = 0;
            score.value = newScore;
        }
    }

private:
    std::unordered_map<entt::entity, float> accumulators;
};
