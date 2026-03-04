#pragma once

#include <entt.hpp>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <cmath>

extern "C" {
    #include <raylib.h>
}

#include "../Components/Transform.hpp"
#include "../Components/Rendering.hpp"
#include "../Components/Gameplay.hpp"
#include "../Components/BlockGeneration.hpp"
#include "../Components/PowerUp.hpp"

// Sistema que genera bloques/plataformas dinámicamente
class BlockSpawnSystem {
public:
    BlockSpawnSystem() {
        std::srand(static_cast<unsigned>(std::time(nullptr)));
    }

    // Provide two block tile textures (optional). If set, spawned blocks will
    // receive a `Sprite` component using one of these textures (50/50).
    void setBlockTextures(Texture2D a, Texture2D b) {
        m_blockTextureA = a;
        m_blockTextureB = b;
        m_hasBlockTextures = true;
    }

    // Provide textures to use for each power-up type (optional).
    void setPowerupTextures(Texture2D coin, Texture2D live, Texture2D time, Texture2D inv) {
        m_powerupTexture = coin;
        m_powerupLiveTexture = live;
        m_powerupTimeTexture = time;
        m_powerupInvTexture = inv;
        m_hasPowerupTextures = true;
    }

    void setSpikeTextures(Texture2D top, Texture2D lower) {
        m_spikeTopTexture = top;
        m_spikeLowerTexture = lower;
        m_hasSpikeTextures = (top.id != 0 && lower.id != 0);
    }

    // Constantes para generación de power-ups y valores por defecto
    static constexpr int POWERUP_SPAWN_CHANCE = 35; // porcentaje de generacion por plataforma
    static constexpr float POWERUP_SIZE = 23.0f;
    static constexpr float POWERUP_Y_OFFSET = 8.0f;
    static constexpr float DEFAULT_SCROLL_SPEED = 50.0f;
    static constexpr float TIMEBONUS_VALUE = 15.0f; // segundos
    static constexpr float EXTRALIFE_VALUE = 1.0f; // vidas
    static constexpr float SHIELD_DURATION = 8.0f; // segundos
    static constexpr float SCORE_MULTIPLIER = 3.0f;
    static constexpr float SCORE_MULTIPLIER_TIME = 10.0f;
    
    // Inicializar bloques iniciales
    void init(entt::registry& registry, entt::entity configEntity) {
        auto& config = registry.get<BlockSpawnConfig>(configEntity);
        
        // Limpiar bloques existentes
        auto view = registry.view<Block>();
        for (auto entity : view) {
            registry.destroy(entity);
        }
        
        config.nextBlockId = 0;
        
        // Crear plataforma inicial compuesta (donde aterriza el jugador)
        float startPlatformY = config.screenHeight * 0.75f;

        // Decide a composite start platform: 120px (2x60) or 180px (3x60)
        int startPlatformTotal = (std::rand() % 2 == 0) ? 120 : 180;
        if (startPlatformTotal > config.screenWidth - 30) startPlatformTotal = config.screenWidth - 30;
        int startSegments = (startPlatformTotal == 180) ? 3 : 2;
        float startSegmentWidth = static_cast<float>(startPlatformTotal) / static_cast<float>(startSegments);
        float startPlatformX = (config.screenWidth - startPlatformTotal) / 2.0f;

        // Color for the start platform
        Color startCol = {200, 150, 50, 255};

        // Allocate a platform id and spawn segments WITHOUT power-ups
        int startPlatformId = config.nextBlockId++;
        for (int i = 0; i < startSegments; ++i) {
            float segX = startPlatformX + i * startSegmentWidth;
            auto e = spawnBlockAt(registry, config, segX, startPlatformY, startSegmentWidth, startCol, false, startPlatformId);
            if (i == 0) registry.emplace<BlockSegment>(e, BlockSegment(SegmentType::Left));
            else if (i == startSegments - 1) registry.emplace<BlockSegment>(e, BlockSegment(SegmentType::Right));
            else registry.emplace<BlockSegment>(e, BlockSegment(SegmentType::Middle));
        }
        
        // Generar plataformas iniciales hacia arriba
        int numInitialPlatforms = 4;
        for (int i = 1; i <= numInitialPlatforms; ++i) {
            float yPos = startPlatformY - (i * config.verticalSpacing);
            spawnPlatformAt(registry, config, yPos);
        }
    }
    
    // Actualizar: generar nuevos bloques cuando sea necesario
    void update(entt::registry& registry, entt::entity configEntity) {
        auto& config = registry.get<BlockSpawnConfig>(configEntity);
        
        // Buscar el bloque más alto (menor Y)
        float highestY = 999999.0f;
        bool hasBlocks = false;
        
        auto view = registry.view<Block, Position>();
        for (auto entity : view) {
            auto& block = view.get<Block>(entity);
            if (!block.active) continue;
            
            auto& pos = view.get<Position>(entity);
            if (pos.y < highestY) {
                highestY = pos.y;
                hasBlocks = true;
            }
        }
        
        // Generar nuevo bloque si el más alto está por debajo del threshold
        if (!hasBlocks || highestY > config.spawnThreshold) {
            spawnRow(registry, config);
        }
    }
    
private:
    // Generar una nueva fila de bloques
    void spawnRow(entt::registry& registry, BlockSpawnConfig& config) {
        // Buscar el bloque más alto para calcular la posición
        entt::entity highestEntity = entt::null;
        float highestY = 999999.0f;
        
        auto view = registry.view<Block, Position>();
        for (auto entity : view) {
            auto& block = view.get<Block>(entity);
            if (!block.active) continue;
            
            auto& pos = view.get<Position>(entity);
            if (pos.y < highestY) {
                highestY = pos.y;
                highestEntity = entity;
            }
        }
        
        // Calcular posición Y
        float yPos;
        if (highestEntity != entt::null) {
            yPos = highestY - config.verticalSpacing;
        } else {
            yPos = -34.0f; // Fuera de pantalla arriba
        }
        
        spawnPlatformAt(registry, config, yPos);
    }
    
    // Generar una plataforma en una posición Y específica
    void spawnPlatformAt(entt::registry& registry, BlockSpawnConfig& config, float yPos) {
        // Choose total platform width: either 120px (2 segments of 60px) or 180px (3 segments of 60px)
        int platformTotalWidth = (std::rand() % 2 == 0) ? 120 : 180;
        if (platformTotalWidth > config.screenWidth - 30) {
            platformTotalWidth = config.screenWidth - 30;
        }

        int segments = (platformTotalWidth == 180) ? 3 : 2;
        // Each segment will be 60px wide
        float segmentWidth = static_cast<float>(platformTotalWidth) / static_cast<float>(segments);

        // Calcular posición X usando el ancho total (mantiene la lógica de ajuste/overlap)
        int x = calculateXPosition(registry, config, yPos, platformTotalWidth);

        // Generar color aleatorio para la plataforma
        Color col = {
            200,
            static_cast<unsigned char>(100 + (std::rand() % 155)),
            50,
            255
        };

        // Allocate a single platform id for all segments
        int platformId = config.nextBlockId++;

        // Spawn each segment as an individual block entity; center segment may host power-ups
        for (int i = 0; i < segments; ++i) {
            float segX = static_cast<float>(x) + i * segmentWidth;
            bool allowPowerUpOnThisSegment = (i == segments / 2);
            auto entity = spawnBlockAt(registry, config, segX, yPos, segmentWidth, col, allowPowerUpOnThisSegment, platformId);

            // Tag segment type for future sprite selection
            if (i == 0) registry.emplace<BlockSegment>(entity, BlockSegment(SegmentType::Left));
            else if (i == segments - 1) registry.emplace<BlockSegment>(entity, BlockSegment(SegmentType::Right));
            else registry.emplace<BlockSegment>(entity, BlockSegment(SegmentType::Middle));
        }
    }
    
    // Calcular posición X basándose en bloques cercanos
    int calculateXPosition(entt::registry& registry, const BlockSpawnConfig& config, 
                          float yPos, int platformWidth) {
        int x = 0;
        
        // Buscar bloque de referencia (el más cercano DEBAJO)
        entt::entity refEntity = entt::null;
        float closestDist = 999999.0f;
        
        auto view = registry.view<Block, Position, Size>();
        for (auto entity : view) {
            auto& block = view.get<Block>(entity);
            if (!block.active) continue;
            
            auto& pos = view.get<Position>(entity);
            
            // Solo considerar bloques DEBAJO del nuevo
            if (pos.y > yPos) {
                float dist = std::abs(pos.y - yPos);
                if (dist < closestDist) {
                    closestDist = dist;
                    refEntity = entity;
                }
            }
        }
        
        // Si hay referencia, posicionar relativamente
        if (refEntity != entt::null) {
            auto& refPos = registry.get<Position>(refEntity);
            auto& refSize = registry.get<Size>(refEntity);
            
            float refCenterX = refPos.x + refSize.width / 2.0f;
            int dir = (std::rand() % 2 == 0) ? -1 : 1;
            
            float rawOffset = static_cast<float>(config.minHorizontalOffset) + 
                          static_cast<float>(std::rand() % static_cast<int>(config.maxHorizontalOffset - 
                                                         config.minHorizontalOffset + 1));

            float safeMaxOffset = static_cast<float>(config.maxHorizontalOffset);
            // Attempt to compute player's max horizontal reach from JumpForce, Gravity and HorizontalSpeed
            auto pview = registry.view<Player, HorizontalSpeed, JumpForce, Gravity>();
            if (pview.begin() != pview.end()) {
                entt::entity player = *pview.begin();
                auto &hSpeed = registry.get<HorizontalSpeed>(player);
                auto &jforce = registry.get<JumpForce>(player);
                auto &grav = registry.get<Gravity>(player);

                float v0 = jforce.value;
                float g = grav.value > 0.0f ? grav.value : 1100.0f;
                if (v0 < 0.0f && g > 0.0f) {
                    float flightTime = (-2.0f * v0) / g;
                    float reach = hSpeed.value * flightTime;
                    safeMaxOffset = std::max( static_cast<float>(config.minHorizontalOffset), reach * 0.97f );
                }
            }

            float offset = std::min(rawOffset, safeMaxOffset);
            
            float newCenterX = refCenterX + dir * offset;
            
            // Clamp horizontalmente
            if (newCenterX < platformWidth / 2.0f + 10) {
                newCenterX = platformWidth / 2.0f + 10;
            }
            if (newCenterX > config.screenWidth - platformWidth / 2.0f - 10) {
                newCenterX = config.screenWidth - platformWidth / 2.0f - 10;
            }
            
            x = static_cast<int>(newCenterX - platformWidth / 2.0f);
        } else {
            // Sin referencia, posición aleatoria
            x = 10 + (std::rand() % (config.screenWidth - platformWidth - 20));
        }
        
        // Ajustar para evitar overlaps con bloques cercanos
        x = adjustForOverlaps(registry, config, yPos, x, platformWidth);
        
        return x;
    }
    
    // Ajustar X para evitar overlaps con bloques cercanos
    int adjustForOverlaps(entt::registry& registry, const BlockSpawnConfig& config,
                         float yPos, int x, int platformWidth) {
        const float verticalCheckRange = config.verticalSpacing * 1.2f;
        bool needsAdjustment = true;
        int adjustAttempts = 0;
        
        while (needsAdjustment && adjustAttempts < 10) {
            needsAdjustment = false;
            
            auto view = registry.view<Block, Position, Size>();
            for (auto entity : view) {
                auto& block = view.get<Block>(entity);
                if (!block.active) continue;
                
                auto& otherPos = view.get<Position>(entity);
                
                // Solo verificar bloques DEBAJO
                if (otherPos.y <= yPos) continue;
                
                float verticalDist = otherPos.y - yPos;
                if (verticalDist < verticalCheckRange) {
                    auto& otherSize = view.get<Size>(entity);
                    
                    float newLeft = static_cast<float>(x);
                    float newRight = newLeft + platformWidth;
                    float otherLeft = otherPos.x;
                    float otherRight = otherLeft + otherSize.width;
                    
                    // Calcular overlap
                    float overlapLeft = std::max(newLeft, otherLeft);
                    float overlapRight = std::min(newRight, otherRight);
                    float overlapWidth = overlapRight - overlapLeft;
                    
                    if (overlapWidth > 0) {
                        needsAdjustment = true;
                        
                        // Intentar mover a la derecha o izquierda
                        int xRight = static_cast<int>(otherRight + config.minSafeHorizontalGap);
                        int xLeft = static_cast<int>(otherLeft - platformWidth - 
                                                    config.minSafeHorizontalGap);
                        
                        bool canGoRight = (xRight + platformWidth <= config.screenWidth - 10);
                        bool canGoLeft = (xLeft >= 10);
                        
                        if (canGoRight && canGoLeft) {
                            float newCenterX = newLeft + platformWidth / 2.0f;
                            float otherCenterX = otherLeft + otherSize.width / 2.0f;
                            x = (newCenterX > otherCenterX) ? xRight : xLeft;
                        } else if (canGoRight) {
                            x = xRight;
                        } else if (canGoLeft) {
                            x = xLeft;
                        } else {
                            x = (config.screenWidth - platformWidth) / 2;
                        }
                        
                        // Clamp final
                        if (x < 10) x = 10;
                        if (x + platformWidth > config.screenWidth - 10) {
                            x = config.screenWidth - platformWidth - 10;
                        }
                        
                        break;
                    }
                }
            }
            
            adjustAttempts++;
        }
        
        return x;
    }
    
    // Crear una entidad de bloque
    // Now returns the created entity so callers can tag it (e.g., segment type)

    // Crear una entidad de spike en una posición aleatoria dentro del bloque
    entt::entity spawnSpikeAt(entt::registry& registry, BlockSpawnConfig& config,
                              float blockX, float blockY, float blockWidth, bool isTop) {
        if (!m_hasSpikeTextures) return entt::null;
        
        auto entity = registry.create();
        
        // Calcular dimensiones del spike (40% del ancho del bloque)
        float spikeWidth = blockWidth * SPIKE_WIDTH_RATIO;
        float spikeHeight = static_cast<float>(config.tileHeight) * 0.5f; // 50% de la altura del bloque
        
        // Posición X aleatoria dentro del bloque, dejando espacio seguro
        float maxOffset = blockWidth - spikeWidth;
        float randomOffset = static_cast<float>(std::rand() % static_cast<int>(maxOffset + 1));
        float spikeX = blockX + randomOffset;
        
        // Posición Y: encima del bloque si isTop, debajo si es lower
        float spikeY = isTop ? (blockY - spikeHeight) : (blockY + config.tileHeight);
        
        // Componentes básicos
        registry.emplace<Position>(entity, spikeX, spikeY);
        registry.emplace<Size>(entity, spikeWidth, spikeHeight);
        registry.emplace<Spike>(entity, isTop);
        registry.emplace<ScrollableY>(entity, DEFAULT_SCROLL_SPEED);
        registry.emplace<BoxCollider>(entity);
        
        // Sprite
        Texture2D tex = isTop ? m_spikeTopTexture : m_spikeLowerTexture;
        if (tex.id != 0) {
            Sprite spriteComp(tex, 1, 1);
            spriteComp.currentRow = 0;
            spriteComp.currentFrame = 0;
            spriteComp.maxFrames = 1;
            spriteComp.frameTime = 0.1f;
            registry.emplace<Sprite>(entity, spriteComp);
        }
        
        return entity;
    }

    entt::entity spawnBlockAt(entt::registry& registry, BlockSpawnConfig& config,
                     float x, float y, float width, Color color,
                     bool allowPowerUp = true, int platformId = -1) {
        auto entity = registry.create();
        
        // Use platformId as the block's id when provided to group segments
        if (platformId >= 0) registry.emplace<Block>(entity, platformId);
        else registry.emplace<Block>(entity, config.nextBlockId++);

        // Tag block with its platform id para agrupar
        if (platformId >= 0) registry.emplace<Platform>(entity, platformId);
        else registry.emplace<Platform>(entity, config.nextBlockId - 1);
        registry.emplace<Position>(entity, x, y);
        registry.emplace<Size>(entity, width, static_cast<float>(config.tileHeight));
        registry.emplace<RenderRect>(entity, color);
        // If two block textures have been provided, attach a Sprite component
        // choosing one of them at random (50/50). These textures are expected
        // to be single-frame images (columns=1, rows=1) and will be scaled to
        // the block `Size` when rendered.
        if (m_hasBlockTextures) {
            int pick = std::rand() % 2;
            Texture2D tex = (pick == 0) ? m_blockTextureA : m_blockTextureB;
            if (tex.id != 0) {
                Sprite spriteComp(tex, 1, 1);
                spriteComp.currentRow = 0;
                spriteComp.currentFrame = 0;
                spriteComp.maxFrames = 1;
                spriteComp.frameTime = 0.1f;
                registry.emplace<Sprite>(entity, spriteComp);
            }
        }
        registry.emplace<ScrollableY>(entity, DEFAULT_SCROLL_SPEED);

        // Opcional: añadir collider
        registry.emplace<BoxCollider>(entity);

        // Spawn mutuamente excluyente: primero verificar spike (20%), luego power-up (35%)
        if (allowPowerUp) {
            int spawnChance = std::rand() % 100;
            
            // Intentar spawn de spike (20% de probabilidad)
            if (spawnChance < SPIKE_SPAWN_CHANCE && m_hasSpikeTextures) {
                // Decidir si es spike-top (arriba) o spike-lower (abajo) aleatoriamente
                bool isTop = (std::rand() % 2) == 0;
                spawnSpikeAt(registry, config, x, y, width, isTop);
            }
            // Si no hay spike, intentar spawn de power-up (35% de probabilidad)
            else if (spawnChance >= SPIKE_SPAWN_CHANCE && spawnChance < (SPIKE_SPAWN_CHANCE + POWERUP_SPAWN_CHANCE)) {
                int pick = std::rand() % 100;
                PowerUpType ptype = PowerUpType::TimeBonus;
                Color pcolor = GOLD;
                float pvalue = TIMEBONUS_VALUE; // segundos or multiplier depending on type
                float pduration = 0.0f;
                // probabilidades de los power ups:
                // - TimeBonus: 45%
                // - ScoreMultiplier: 15%
                // - Shield: 25%
                // - ExtraLife: 15%
                if (pick >= 45 && pick < 60) { ptype = PowerUpType::ScoreMultiplier; pcolor = PINK; pvalue = SCORE_MULTIPLIER; pduration = SCORE_MULTIPLIER_TIME; }
                else if (pick >= 60 && pick < 85) { ptype = PowerUpType::Shield; pcolor = PURPLE; pvalue = 0.0f; pduration = SHIELD_DURATION; }
                else if (pick >= 85) { ptype = PowerUpType::ExtraLife; pcolor = GREEN; pvalue = EXTRALIFE_VALUE; }
                auto pu = registry.create();
                // Posición centrada sobre el segmento
                float puSize = POWERUP_SIZE;
                float puX = x + (width - puSize) / 2.0f;
                float puY = y - (puSize + POWERUP_Y_OFFSET);
                registry.emplace<PowerUp>(pu, ptype, pvalue, pduration);
                registry.emplace<Position>(pu, puX, puY);
                registry.emplace<Size>(pu, puSize, puSize);
                // If power-up textures are provided, attach the matching
                // sprite for the power-up type. Otherwise, fall back to
                // the colored square RenderRect used previously.
                if (m_hasPowerupTextures) {
                    Texture2D tex{};
                    if (ptype == PowerUpType::ScoreMultiplier) tex = m_powerupTexture;
                    else if (ptype == PowerUpType::ExtraLife) tex = m_powerupLiveTexture;
                    else if (ptype == PowerUpType::TimeBonus) tex = m_powerupTimeTexture;
                    else if (ptype == PowerUpType::Shield) tex = m_powerupInvTexture;

                    if (tex.id != 0) {
                        Sprite ps(tex, 1, 1);
                        ps.currentRow = 0;
                        ps.currentFrame = 0;
                        ps.maxFrames = 1;
                        registry.emplace<Sprite>(pu, ps);
                    } else {
                        registry.emplace<RenderRect>(pu, pcolor);
                    }
                } else {
                    registry.emplace<RenderRect>(pu, pcolor);
                }
                registry.emplace<ScrollableY>(pu, DEFAULT_SCROLL_SPEED);
            }
        }

        return entity;
    }
    private:
        // If set, used to give spawned blocks a Sprite component so RenderSystem
        // can draw them from a spritesheet. The texture is owned elsewhere
        // (e.g. `MainGameState`) and should not be unloaded here.
        Texture2D m_blockTextureA{};
        Texture2D m_blockTextureB{};
        bool m_hasBlockTextures = false;

        // Power-up textures for each type (owned elsewhere). If
        // `m_hasPowerupTextures` is true, spawned power-ups will receive
        // a `Sprite` using the corresponding image.
        Texture2D m_powerupTexture{};      // ScoreMultiplier (coin)
        Texture2D m_powerupLiveTexture{};  // ExtraLife
        Texture2D m_powerupTimeTexture{};  // TimeBonus
        Texture2D m_powerupInvTexture{};   // Shield / Invincible
        bool m_hasPowerupTextures = false;

        // Spike textures (owned elsewhere)
        Texture2D m_spikeTopTexture{};
        Texture2D m_spikeLowerTexture{};
        bool m_hasSpikeTextures = false;
};

