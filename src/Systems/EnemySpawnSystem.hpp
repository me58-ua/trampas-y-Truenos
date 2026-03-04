#pragma once

#include <entt.hpp>
#include <cstdlib>
#include <unordered_set>
#include <limits>

extern "C" {
    #include <raylib.h>
}

#include "../Components/Transform.hpp"
#include "../Components/Rendering.hpp"
#include "../Components/Gameplay.hpp"
#include "../Components/BlockGeneration.hpp"

// Sistema que genera enemigos sobre bloques nuevos
class EnemySpawnSystem {
public:
    EnemySpawnSystem() = default;

    void setTexture(Texture2D tex) {
        enemyTexture = tex;
    }
    
    // Inicializar: marcar todos los bloques existentes como procesados
    void init(entt::registry& registry) {
        auto blockView = registry.view<Block>();
        
        for (auto entity : blockView) {
            // Marcar como procesado para no generar enemigos en bloques iniciales
            if (!registry.all_of<EnemyProcessed>(entity)) {
                registry.emplace<EnemyProcessed>(entity);
            }
        }
    }
    
    // Actualizar: generar enemigos en bloques no procesados
    void update(entt::registry& registry, entt::entity configEntity) {
        auto& enemyConfig = registry.get<EnemySpawnConfig>(configEntity);
        
        // Buscar bloques sin el tag EnemyProcessed
        auto blockView = registry.view<Block, Position, Size, Platform>(entt::exclude<EnemyProcessed>);

        // Track platforms we've handled this update to ensure max 1 enemy per platform
        std::unordered_set<int> handledPlatforms;

        for (auto blockEntity : blockView) {
            auto& block = blockView.get<Block>(blockEntity);
            if (!block.active) continue;

            auto& platform = blockView.get<Platform>(blockEntity);
            int pid = platform.id;

            // If we've already handled this platform, just mark this block as processed and continue
            if (handledPlatforms.find(pid) != handledPlatforms.end()) {
                registry.emplace<EnemyProcessed>(blockEntity);
                continue;
            }

            auto& blockPos = blockView.get<Position>(blockEntity);
            auto& blockSize = blockView.get<Size>(blockEntity);

            // Generar enemigo con probabilidad
            float randomValue = static_cast<float>(GetRandomValue(0, 10000)) / 10000.0f;

            if (randomValue <= enemyConfig.spawnProbability) {
                spawnEnemyOnBlock(registry, enemyConfig, blockEntity);
            }
            // Mark platform as handled (attempted or not) so we only try once per platform
            handledPlatforms.insert(pid);

            // Mark this specific block as processed
            registry.emplace<EnemyProcessed>(blockEntity);
        }
    }
    
    // Generar enemigos en bloques específicos (para excluir algunos)
    void updateWithExclusion(entt::registry& registry, entt::entity configEntity, 
                            entt::entity excludedBlock) {
        auto& enemyConfig = registry.get<EnemySpawnConfig>(configEntity);
        
        auto blockView = registry.view<Block, Position, Size, Platform>(entt::exclude<EnemyProcessed>);

        std::unordered_set<int> handledPlatforms;

        // If excludedBlock is valid, get its platform id so we can exclude whole platform
        int excludedPlatformId = -1;
        if (excludedBlock != entt::null && registry.all_of<Platform>(excludedBlock)) {
            excludedPlatformId = registry.get<Platform>(excludedBlock).id;
        }

        for (auto blockEntity : blockView) {
            auto& platform = blockView.get<Platform>(blockEntity);
            int pid = platform.id;

            // Skip blocks belonging to excluded platform
            if (pid == excludedPlatformId) {
                registry.emplace<EnemyProcessed>(blockEntity);
                handledPlatforms.insert(pid);
                continue;
            }

            // If we've already handled this platform, mark this block processed
            if (handledPlatforms.find(pid) != handledPlatforms.end()) {
                registry.emplace<EnemyProcessed>(blockEntity);
                continue;
            }

            auto& block = blockView.get<Block>(blockEntity);
            if (!block.active) {
                continue;
            }

            auto& blockPos = blockView.get<Position>(blockEntity);
            auto& blockSize = blockView.get<Size>(blockEntity);

            // Generar con probabilidad
            float randomValue = static_cast<float>(GetRandomValue(0, 10000)) / 10000.0f;

            if (randomValue <= enemyConfig.spawnProbability) {
                spawnEnemyOnBlock(registry, enemyConfig, blockEntity);
            }
            handledPlatforms.insert(pid);

            registry.emplace<EnemyProcessed>(blockEntity);
        }
    }
    
private:
    Texture2D enemyTexture = { 0 };

    void spawnEnemyOnBlock(entt::registry& registry, const EnemySpawnConfig& config,
                          entt::entity blockEntity) {
        // Determine platformas bounds (minX .. maxRight) for the platform this block belongs to
        float minX = std::numeric_limits<float>::infinity();
        float maxRight = -std::numeric_limits<float>::infinity();
        // By design all segments of a platform should share the same Y and height.
        float topY = std::numeric_limits<float>::infinity();
        float height = 0.0f;

        int platformId = -1;
        if (registry.all_of<Platform>(blockEntity)) {
            platformId = registry.get<Platform>(blockEntity).id;
        }

        if (platformId >= 0) {
            // Iterate blocks to find those with the same platform id
            auto view = registry.view<Block, Position, Size, Platform>();
            for (auto e : view) {
                auto &plat = view.get<Platform>(e);
                if (plat.id != platformId) continue;
                auto &p = view.get<Position>(e);
                auto &s = view.get<Size>(e);
                if (p.x < minX) minX = p.x;
                if (p.x + s.width > maxRight) maxRight = p.x + s.width;
                // accumulate topY as minimum Y (topmost) and height as maximum segment height
                if (p.y < topY) topY = p.y;
                if (s.height > height) height = s.height;
            }
        }

        // Fallback: if we didn't find platform segments, use the block's own bounds
        if (minX == std::numeric_limits<float>::infinity()) {
            if (!registry.all_of<Position, Size>(blockEntity)) return; // safety
            auto &bp = registry.get<Position>(blockEntity);
            auto &bs = registry.get<Size>(blockEntity);
            minX = bp.x;
            maxRight = bp.x + bs.width;
            topY = bp.y;
            height = bs.height;
        }

        float platformWidth = maxRight - minX;

        // Calcular posición del enemigo (centro de la plataforma en X, encima en Y)
        float enemyX = minX + platformWidth / 2.0f;
        float enemyY = topY - config.enemyRadius;

        Rectangle platformBounds = { minX, topY, platformWidth, height };

        // Crear entidad de enemigo
        auto enemyEntity = registry.create();

        // Dirección aleatoria inicial
        float velocityX = config.enemySpeed;
        if (GetRandomValue(0, 1) == 0) {
            velocityX = -velocityX;
        }

        registry.emplace<Enemy>(enemyEntity, velocityX, platformBounds);
        registry.emplace<Position>(enemyEntity, enemyX, enemyY);
        registry.emplace<RenderCircle>(enemyEntity, config.enemyRadius, RED);
        registry.emplace<CircleCollider>(enemyEntity, config.enemyRadius);
        registry.emplace<ScrollableY>(enemyEntity, 50.0f); // Misma velocidad que bloques
    
        // --- Añadir Sprite al enemigo ---
        if (enemyTexture.id != 0) {
            Sprite sprite(enemyTexture, 6, 6);
            sprite.currentRow = 4; // Fila 5 (índice 4)
            sprite.maxFrames = 5;
            sprite.frameTime = 0.1f;
            
            registry.emplace<Sprite>(enemyEntity, sprite);
        }
    
    }
};
