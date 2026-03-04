#pragma once

#include <entt.hpp>
#include "../Components/Gameplay.hpp"

namespace DamageUtils {
    /**
     * Aplica daño al jugador, respetando escudos e invulnerabilidad
     * @param registry Registro ECS
     * @param player Entidad del jugador
     * @param attacker Entidad atacante (será destruida)
     * @param damage Cantidad de daño a aplicar (por defecto 1)
     */
    inline void applyDamageToPlayer(entt::registry& registry, entt::entity player, entt::entity attacker, int damage = 1) {
        // Obtener o crear componente Lives
        if (!registry.all_of<Lives>(player)) {
            registry.emplace<Lives>(player, 5); // 5 vidas por defecto
        }
        
        auto& lives = registry.get<Lives>(player);
        
        // Verificar si tiene escudo activo
        if (registry.all_of<Shield>(player)) {
            auto& shield = registry.get<Shield>(player);
            if (shield.remaining > 0.0f) {
                // El escudo absorbe el daño, no se pierde vida
                registry.destroy(attacker);
                return;
            } else {
                // Escudo expirado, remover componente
                registry.remove<Shield>(player);
            }
        }
        
        // Restar vida
        lives.value -= damage;
        
        // Destruir el atacante
        registry.destroy(attacker);
        
        // Aplicar invulnerabilidad temporal (2 segundos)
        registry.emplace<Invulnerable>(player, 2.0f);
        
        // Opcional: Aquí podrías añadir efectos de sonido o visuales
        // PlaySound(hitSound);
    }
}
