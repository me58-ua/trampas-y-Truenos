#pragma once

#include <entt.hpp>
#include <cmath>

extern "C" {
    #include <raylib.h>
}
#include "../Components/Transform.hpp"
#include "../Components/Rendering.hpp"
#include "../Components/Gameplay.hpp"
#include "../Components/Physics.hpp"
#include "../Components/PowerUp.hpp"

// Sistema unificado de renderizado
class RenderSystem {
public:
    RenderSystem() = default;

    // --- Inicializar texturas ---
    void init(Texture2D sky, Texture2D wall, Texture2D l1, Texture2D l2) {
        bgSky = sky;
        bgWall = wall;
        lightning1 = l1;
        lightning2 = l2;
    }
    void setPowerupTextures(Texture2D coin, Texture2D live, Texture2D time, Texture2D inv) {
        m_powerupTexture = coin;
        m_powerupLiveTexture = live;
        m_powerupTimeTexture = time;
        m_powerupInvTexture = inv;
        m_hasPowerupTextures = true;
    }
    
    // Renderizar todo (llamar dentro de BeginDrawing/EndDrawing)
    void render(entt::registry& registry, bool isPaused = false) {
        // Orden de renderizado (de fondo a frente):
        // 0. Fondos
        // 1. Bloques
        // 2. Spikes
        // 3. Power ups
        // 4. Enemigos
        // 5. Jugador.

        renderBackground(registry, isPaused);
        renderBlocks(registry);
        renderSpikes(registry);
        renderPowerUps(registry);
        renderEnemies(registry);
        renderPlayer(registry);
    }
    
    // Renderizar con información de debug
    void renderWithDebug(entt::registry& registry, bool showColliders = false) {
        render(registry);
        
        if (showColliders) {
            renderColliders(registry);
        }
    }
    
private:

    // --- Variables para fondo y efectos ---
    Texture2D bgSky = { 0 };
    Texture2D bgWall = { 0 };
    Texture2D lightning1 = { 0 };
    Texture2D lightning2 = { 0 };

    // Variables para rayos
    float lightningTimer = 1.0f;
    bool isFlashing = false;
    float flashIntensity = 0.0f;
    int activeLightning = 0;

    // Scroll del muro
    float wallScrollY = 0.0f;
    const float SCROLL_SPEED = 50.0f; // Misma velocidad que los bloques

    // Constantes para animación de "bobbing" de power-ups
    static constexpr float POWERUP_BOB_FREQ_MULT = 3.0f; // frecuencia multiplicadora sobre GetTime()
    static constexpr float POWERUP_BOB_AMPLITUDE = 3.0f; // amplitud en píxeles
    static constexpr float POWERUP_PHASE_MULT = 0.1f; // multiplicador para fase pseudo-aleatoria

    // --- CONSTANTES DE ANIMACIÓN ---
    static constexpr int JUMP_ROW = 3;
    static constexpr int RUN_ROW = 2;
    static constexpr int LANDING_FRAME = 5;
    static constexpr int FALLING_FRAME = 4;
    static constexpr int JUMP_MAX_FRAMES = 6;
    static constexpr int RUN_MAX_FRAMES = 5;
    
    static constexpr float FLIP_VELOCITY_THRESHOLD = 0.1f;
    static constexpr float LANDING_DURATION = 0.15f;
    static constexpr float ASCENDING_VELOCITY_THRESHOLD = -100.0f;
    static constexpr float FLOATING_VELOCITY_THRESHOLD = 100.0f;
    
    static constexpr float VISUAL_WIDTH = 50.0f;
    static constexpr float VISUAL_HEIGHT = 55.0f;


    // --- RENDERIZADO DE FONDO ---
    void renderBackground(entt::registry& registry, bool isPaused = false) {
        float dt = isPaused ? 0.0f : GetFrameTime(); // No avanzar si está pausado
        int sw = GetScreenWidth();
        int sh = GetScreenHeight();
        
        // Obtener el multiplicador de velocidad del juego
        float speedMultiplier = 1.0f;
        auto gameSpeedView = registry.view<GameSpeed>();
        for (auto entity : gameSpeedView) {
            auto& gameSpeed = gameSpeedView.get<GameSpeed>(entity);
            speedMultiplier = gameSpeed.multiplier;
            break;
        }

        // 1. CIELO (bg_sky_alone) - (Igual que antes)
        if (bgSky.id != 0) {
            float scaleX = (float)sw / bgSky.width;
            float scaleY = (float)sh / bgSky.height;
            float scale = (scaleX > scaleY) ? scaleX : scaleY;
            float newWidth = bgSky.width * scale;
            float newHeight = bgSky.height * scale;
            
            float offsetX = (sw - newWidth) / 2.0f;
            float offsetY = (sh - newHeight) / 2.0f;
            
            Rectangle source = { 0.0f, 0.0f, (float)bgSky.width, (float)bgSky.height };
            Rectangle dest = { offsetX, offsetY, newWidth, newHeight };
            
            DrawTexturePro(bgSky, source, dest, { 0, 0 }, 0.0f, WHITE);
        }

        // 2. LÓGICA DE RAYOS (Igual que antes)
        if (!isFlashing) {
            lightningTimer -= dt;
            if (lightningTimer <= 0) {
                isFlashing = true;
                flashIntensity = 1.0f;
                activeLightning = GetRandomValue(1, 2);
                lightningTimer = (float)GetRandomValue(20, 60) / 10.0f;
            }
        } else {
            float decaySpeed = 2.0f + (flashIntensity * 5.0f);
            flashIntensity -= dt * decaySpeed;
            if (flashIntensity <= 0.0f) {
                flashIntensity = 0.0f;
                isFlashing = false;
                activeLightning = 0;
            }
        }

        // 3. DIBUJAR RAYOS (Igual que antes)
        if (isFlashing && activeLightning != 0) {
            Texture2D* lTex = (activeLightning == 1) ? &lightning1 : &lightning2;
            if (lTex->id != 0) {
                float xPos = (activeLightning == 1) ? 0.0f : (float)(sw - lTex->width);
                Color lightningColor = WHITE;
                lightningColor.a = (unsigned char)(255 * flashIntensity);
                DrawTextureEx(*lTex, { xPos, 0.0f }, 0.0f, 1.0f, lightningColor);
            }
        }

        // 4. FLASH (Igual que antes)
        if (isFlashing) {
            float alpha = flashIntensity * 0.5f; 
            DrawRectangle(0, 0, sw, sh, ColorAlpha(WHITE, alpha));
        }

        // 5. MURO TILEABLE (bg_tileable-wall) - CON VELOCIDAD DINÁMICA
        if (bgWall.id != 0) {
            float scale = 0.5f; // Escala reducida
            float scaledHeight = bgWall.height * scale;
            float scaledWidth = bgWall.width * scale;

            // Actualizar scroll con multiplicador de velocidad
            wallScrollY += SCROLL_SPEED * speedMultiplier * dt;
            
            // Si el primer bloque ya bajó completamente (pasó su altura), reseteamos
            // para mantener la precisión de flotantes, aunque visualmente es un loop.
            if (wallScrollY >= scaledHeight) {
                wallScrollY -= scaledHeight;
            }

            // Centrar horizontalmente
            float wallX = (sw - scaledWidth) / 2.0f;

            // Dibujar tantas copias como sean necesarias para cubrir la pantalla
            // Empezamos dibujando desde arriba (restamos scaledHeight para que haya uno entrando)
            // Calculamos cuántos tiles necesitamos verticalmente
            int numTiles = (int)(sh / scaledHeight) + 2; 

            // Offset inicial: queremos que wallScrollY sea el desplazamiento hacia abajo.
            // Empezamos dibujando uno "arriba" de la pantalla que va bajando.
            // La posición Y base es wallScrollY.
            // El tile base está en wallScrollY.
            // El tile anterior está en wallScrollY - scaledHeight.
            // El tile siguiente está en wallScrollY + scaledHeight.
            
            // Dibujamos desde -1 hasta numTiles para asegurar cobertura
            for (int i = -1; i < numTiles; i++) {
                float yPos = wallScrollY + (i * scaledHeight);
                DrawTextureEx(bgWall, { wallX, yPos }, 0.0f, scale, WHITE);
            }
        }
    }

    // Optional: textures used to draw power-ups directly if a Sprite
    // component is not present on the entity. These are owned elsewhere.
    Texture2D m_powerupTexture{};      // ScoreMultiplier (coin)
    Texture2D m_powerupLiveTexture{};  // ExtraLife
    Texture2D m_powerupTimeTexture{};  // TimeBonus
    Texture2D m_powerupInvTexture{};   // Shield
    bool m_hasPowerupTextures = false;

    // ===== RENDERIZAR POWER-UPS =====
    void renderPowerUps(entt::registry& registry, bool isPaused = false) {
        // Don't require RenderRect here: power-ups may have a Sprite but
        // not a RenderRect. Iterate over PowerUp+Position+Size and query
        // RenderRect only when needed.
        static float frozenTime = 0.0f;
        if (!isPaused) {
            frozenTime = static_cast<float>(GetTime());
        }

        
        auto view = registry.view<PowerUp, Position, Size>();
        float t = frozenTime;
        for (auto entity : view) {
            auto &pu = view.get<PowerUp>(entity);
            auto &pos = view.get<Position>(entity);
            auto &size = view.get<Size>(entity);
            RenderRect* render = registry.try_get<RenderRect>(entity);

            // Bobbing vertical para que "flote" un poco
            float phase = (static_cast<uint32_t>(entt::to_integral(entity)) & 0xFF) * POWERUP_PHASE_MULT; // pseudo aleatorio
            float bob = static_cast<float>(std::sin(t * POWERUP_BOB_FREQ_MULT + phase)) * POWERUP_BOB_AMPLITUDE; 
            float px = pos.x;
            float py = pos.y + bob;

            // If a sprite is not attached, prefer any provided direct
            // texture for the specific power-up type (fallback behavior).
            Sprite* sprite = registry.try_get<Sprite>(entity);
            if (!sprite) {
                Texture2D fallback{};
                if (m_hasPowerupTextures) {
                    if (pu.type == PowerUpType::ScoreMultiplier) fallback = m_powerupTexture;
                    else if (pu.type == PowerUpType::ExtraLife) fallback = m_powerupLiveTexture;
                    else if (pu.type == PowerUpType::TimeBonus) fallback = m_powerupTimeTexture;
                    else if (pu.type == PowerUpType::Shield) fallback = m_powerupInvTexture;
                }
                if (fallback.id != 0) {
                    Rectangle source = { 0.0f, 0.0f, (float)fallback.width, (float)fallback.height };
                    Rectangle dest = { px, py, size.width, size.height };
                    DrawTexturePro(fallback, source, dest, Vector2{0,0}, 0.0f, WHITE);
                    continue;
                }
            }

            // If a sprite is attached, draw it scaled to the power-up size
            if (sprite) {
                float frameW = (float)sprite->texture.width / sprite->columns;
                float frameH = (float)sprite->texture.height / sprite->rows;

                Rectangle source = {
                    sprite->currentFrame * frameW,
                    sprite->currentRow * frameH,
                    sprite->flipX ? -frameW : frameW,
                    frameH
                };

                Rectangle dest = {
                    px,
                    py,
                    size.width,
                    size.height
                };

                DrawTexturePro(sprite->texture, source, dest, Vector2{0,0}, 0.0f, WHITE);
            } else {
                // Dibujar como un cuadrado (no círculo) para diferenciar de enemigos
                Color drawColor = BLACK; // default
                if (render) drawColor = render->color;
                else {
                    // Fallback color based on power-up type to preserve
                    // previous visual distinctions.
                    if (pu.type == PowerUpType::TimeBonus) drawColor = GOLD;
                    else if (pu.type == PowerUpType::ScoreMultiplier) drawColor = PINK;
                    else if (pu.type == PowerUpType::Shield) drawColor = PURPLE;
                    else if (pu.type == PowerUpType::ExtraLife) drawColor = GREEN;
                    else drawColor = WHITE;
                }

                DrawRectangle(
                    static_cast<int>(px),
                    static_cast<int>(py),
                    static_cast<int>(size.width),
                    static_cast<int>(size.height),
                    drawColor
                );
                DrawRectangleLines(
                    static_cast<int>(px),
                    static_cast<int>(py),
                    static_cast<int>(size.width),
                    static_cast<int>(size.height),
                    BLACK
                );
            }
        }
    }

    // ===== RENDERIZAR BLOQUES =====
    void renderBlocks(entt::registry& registry) {
        auto view = registry.view<Block, Position, Size, RenderRect>();
        
        for (auto entity : view) {
            auto& block = view.get<Block>(entity);
            if (!block.active) continue;
            
            auto& pos = view.get<Position>(entity);
            auto& size = view.get<Size>(entity);
            auto& render = view.get<RenderRect>(entity);
            // If the block has a Sprite component, draw the frame from the
            // spritesheet; otherwise fallback to colored rectangles.
            Sprite* sprite = registry.try_get<Sprite>(entity);
            if (sprite) {
                float frameWidth = (float)sprite->texture.width / sprite->columns;
                float frameHeight = (float)sprite->texture.height / sprite->rows;
                // Some frames include transparent padding which makes the
                // visible artwork look smaller than the tile. To compensate,
                // we sample a centered sub-rectangle of the frame (zoom) and
                // scale it to the full block `Size`. This magnifies the
                // visible art while still preserving the block aspect.
                // For block tile images (separate PNGs) use full frame so
                // they stretch exactly to the tile. Set zoom=1.0 to avoid
                // cropping when textures have no transparent padding.
                constexpr float BLOCK_SPRITE_ZOOM = 1.0f; // 1.0 = use whole frame

                float destAspect = size.width / size.height;

                // Base frame top-left
                float frameLeft = sprite->currentFrame * frameWidth;
                float frameTop = sprite->currentRow * frameHeight;

                // Compute zoomed source size while matching destination aspect
                float srcW, srcH;
                // Start by scaling one dimension by zoom, then compute the other
                if ((frameWidth / frameHeight) > destAspect) {
                    // frame is wider than dest -> limit by height
                    srcH = frameHeight * BLOCK_SPRITE_ZOOM;
                    srcW = srcH * destAspect;
                } else {
                    // frame is narrower or similar -> limit by width
                    srcW = frameWidth * BLOCK_SPRITE_ZOOM;
                    srcH = srcW / destAspect;
                }

                // Center the source inside the original frame
                float srcX = frameLeft + (frameWidth - srcW) * 0.5f;
                float srcY = frameTop + (frameHeight - srcH) * 0.5f;

                // Align source coordinates to integer texels to avoid sampling
                // artifacts (gaps) when drawing adjacent tiles. Also align
                // destination to integer pixels to ensure contiguous drawing.
                int srcXi = static_cast<int>(std::round(srcX));
                int srcYi = static_cast<int>(std::round(srcY));
                int srcWi = static_cast<int>(std::round(srcW));
                int srcHi = static_cast<int>(std::round(srcH));

                // Ensure width/height are at least 1
                if (srcWi < 1) srcWi = 1;
                if (srcHi < 1) srcHi = 1;

                Rectangle sourceZoomed = {
                    static_cast<float>(srcXi),
                    static_cast<float>(srcYi),
                    sprite->flipX ? -static_cast<float>(srcWi) : static_cast<float>(srcWi),
                    static_cast<float>(srcHi)
                };

                Rectangle dest = {
                    static_cast<float>(std::round(pos.x)),
                    static_cast<float>(std::round(pos.y)),
                    static_cast<float>(std::round(size.width)),
                    static_cast<float>(std::round(size.height))
                };

                DrawTexturePro(sprite->texture, sourceZoomed, dest, Vector2{0,0}, 0.0f, WHITE);
            } else {
                // Dibujar el bloque
                DrawRectangle(
                    static_cast<int>(pos.x), 
                    static_cast<int>(pos.y),
                    static_cast<int>(size.width), 
                    static_cast<int>(size.height),
                    render.color
                );
                // Opcional: borde del bloque
                DrawRectangleLines(
                    static_cast<int>(pos.x), 
                    static_cast<int>(pos.y),
                    static_cast<int>(size.width), 
                    static_cast<int>(size.height),
                    ColorBrightness(render.color, -0.3f)
                );
            }
        }
    }
    
    // ===== RENDERIZAR SPIKES =====
    void renderSpikes(entt::registry& registry) {
        auto view = registry.view<Spike, Position, Size>();
        
        for (auto entity : view) {
            auto& pos = view.get<Position>(entity);
            auto& size = view.get<Size>(entity);
            
            // Intentar obtener el sprite
            Sprite* sprite = registry.try_get<Sprite>(entity);
            if (sprite && sprite->texture.id != 0) {
                // Dibujar el sprite del spike
                float frameWidth = (float)sprite->texture.width / sprite->columns;
                float frameHeight = (float)sprite->texture.height / sprite->rows;
                
                Rectangle source = {
                    sprite->currentFrame * frameWidth,
                    sprite->currentRow * frameHeight,
                    sprite->flipX ? -frameWidth : frameWidth,
                    frameHeight
                };
                
                Rectangle dest = {
                    pos.x,
                    pos.y,
                    size.width,
                    size.height
                };
                
                DrawTexturePro(sprite->texture, source, dest, Vector2{0,0}, 0.0f, WHITE);
            } else {
                // Fallback: dibujar rectángulo rojo si no hay sprite
                DrawRectangle(
                    static_cast<int>(pos.x),
                    static_cast<int>(pos.y),
                    static_cast<int>(size.width),
                    static_cast<int>(size.height),
                    RED
                );
            }
        }
    }
    
    // ===== RENDERIZAR ENEMIGOS (MODIFICADO) =====
    void renderEnemies(entt::registry& registry, bool isPaused = false) {
        
        // Necesitamos el componente Enemy para la velocidad
        auto view = registry.view<Enemy, Position>();
        
        for (auto entity : view) {
            auto& pos = view.get<Position>(entity);
            auto& enemy = view.get<Enemy>(entity); // Obtenemos datos del enemigo (velocidad)
            
            Sprite* sprite = registry.try_get<Sprite>(entity);

            if (sprite) {
                // --- Animación ---
                if (!isPaused) {
                    sprite->timer += GetFrameTime();
                }
                if (sprite->timer >= sprite->frameTime) {
                    sprite->timer = 0.0f;
                    sprite->currentFrame++;
                    if (sprite->currentFrame >= sprite->maxFrames) {
                        sprite->currentFrame = 0;
                    }
                }

                // --- Flip basado en velocidad ---
                bool flip = (enemy.velocityX < 0); 

                // --- Dibujar Sprite ---
                float frameWidth = (float)sprite->texture.width / sprite->columns;
                float frameHeight = (float)sprite->texture.height / sprite->rows;
                
                // Ancho de fuente negativo hace el flip en DrawTexturePro
                float sourceWidth = flip ? -frameWidth : frameWidth;

                Rectangle source = {
                    sprite->currentFrame * frameWidth,
                    sprite->currentRow * frameHeight,
                    sourceWidth, 
                    frameHeight
                };

                // --- Escala aumentada ---
                float scale = 1.3f; // Doble tamaño (ajusta este valor si es necesario)
                float destW = VISUAL_WIDTH * scale; 
                float destH = VISUAL_HEIGHT * scale;
                
                // Centrar el sprite visualmente respecto a la posición lógica (hitbox)
                // La hitbox (RenderCircle) suele ser pequeña.
                // Ajustamos para que el sprite quede bien centrado.
                
                Rectangle dest = {
                    pos.x - (destW / 2.0f) + 10.0f, // Pequeño ajuste manual si es necesario
                    pos.y - (destH / 2.0f) - 20.0f, // Subirlo un poco si se ve muy abajo
                    destW,
                    destH
                };

                DrawTexturePro(sprite->texture, source, dest, Vector2{0,0}, 0.0f, WHITE);

            } else {
                // FALLBACK
                if (registry.all_of<RenderCircle>(entity)) {
                    auto& circle = registry.get<RenderCircle>(entity);
                    DrawCircleV(Vector2{pos.x, pos.y}, circle.radius, circle.color);
                    DrawCircleLines((int)pos.x, (int)pos.y, circle.radius, ColorBrightness(circle.color, -0.3f));
                }
            }
        }
    }
    
    // ===== RENDERIZAR JUGADOR =====
    void renderPlayer(entt::registry& registry, bool isPaused = false) {
        auto view = registry.view<Player, Position, Size, RenderRect, OnGround, Velocity>();
        
        for (auto entity : view) {
            //para el parpadeo del escudo
            bool hasShield = registry.all_of<Shield>(entity);
            if (hasShield) {
                auto& shield = registry.get<Shield>(entity);
                // Parpadeo más rápido cuando queda poco tiempo
                float blinkSpeed = (shield.remaining < 2.0f) ? 10.0f : 5.0f;
                bool shouldRender = (static_cast<int>(shield.remaining * blinkSpeed) % 2) == 0;
                
                // Si no debe renderizar en este frame, saltar (efecto parpadeo)
                if (!shouldRender) {
                    continue;
                }
            }
            auto& pos = view.get<Position>(entity);
            auto& size = view.get<Size>(entity);
            auto& vel = view.get<Velocity>(entity);
            auto& onGround = view.get<OnGround>(entity);
            
            Sprite* sprite = registry.try_get<Sprite>(entity);
            
            if (sprite) {
                // --- 1. DETECTAR ATERRIZAJE ---
                if (!sprite->wasOnGround && onGround.value) {
                    sprite->isLanding = true;
                    sprite->landingTimer = 0.0f;
                    sprite->currentFrame = LANDING_FRAME;
                    sprite->currentRow = JUMP_ROW;
                }
                sprite->wasOnGround = onGround.value;

                // --- 2. LÓGICA DE DIRECCIÓN (FLIP) ---
                if (vel.x > FLIP_VELOCITY_THRESHOLD) sprite->flipX = false;
                else if (vel.x < -FLIP_VELOCITY_THRESHOLD) sprite->flipX = true;

                // --- 3. MÁQUINA DE ESTADOS DE ANIMACIÓN ---
                
                if (sprite->isLanding) {
                    // === FASE ATERRIZAJE ===
                    sprite->currentRow = JUMP_ROW;
                    sprite->currentFrame = LANDING_FRAME;
                    if (!isPaused) {
                        sprite->landingTimer += GetFrameTime();
                    }
                    if (sprite->landingTimer >= LANDING_DURATION) {
                        sprite->isLanding = false;
                    }
                }
                else if (!onGround.value) {
                    // === FASE AIRE (SALTO) ===
                    sprite->currentRow = JUMP_ROW;
                    sprite->maxFrames = JUMP_MAX_FRAMES;
                    if (!isPaused) {
                        sprite->timer += GetFrameTime();
                    }
                    if (vel.y < ASCENDING_VELOCITY_THRESHOLD) {
                        // --- SUBIENDO (Frames 0, 1, 2) ---
                        if (sprite->timer >= sprite->frameTime) {
                            sprite->timer = 0.0f;
                            if (sprite->currentFrame < 2) {
                                sprite->currentFrame++;
                            } else {
                                sprite->currentFrame = 2; // Se queda en el 3er frame
                            }
                        }
                    } 
                    else if (vel.y >= ASCENDING_VELOCITY_THRESHOLD && vel.y < FLOATING_VELOCITY_THRESHOLD) {
                        // --- FLOTANDO / CUMBRE (Frames 2, 3) ---
                        if (sprite->timer >= sprite->frameTime) {
                            sprite->timer = 0.0f;
                            // Alternar entre 2 y 3
                            if (sprite->currentFrame == 2) sprite->currentFrame = 3;
                            else sprite->currentFrame = 2;
                        }
                    }
                    else {
                        // --- CAYENDO (Frame 4) ---
                        sprite->currentFrame = FALLING_FRAME;
                    }
                } 
                else {
                    // === FASE SUELO (CORRER / IDLE) ===
                    sprite->currentRow = RUN_ROW;
                    sprite->maxFrames = RUN_MAX_FRAMES;
                    
                    // --- Evitar frame vacío al transicionar ---
                    if (sprite->currentFrame >= sprite->maxFrames) {
                        sprite->currentFrame = 0;
                    }
                    
                    if (std::abs(vel.x) > FLIP_VELOCITY_THRESHOLD) { 
                        // Corriendo
                        if (!isPaused) {
                            sprite->timer += GetFrameTime();
                        }
                        if (sprite->timer >= sprite->frameTime) {
                            sprite->timer = 0.0f;
                            sprite->currentFrame++;
                            if (sprite->currentFrame >= sprite->maxFrames) {
                                sprite->currentFrame = 0;
                            }
                        }
                    } else {
                        // Quieto
                        sprite->currentFrame = 0;
                    }
                }

                // 4. DIBUJAR
                float frameWidth = (float)sprite->texture.width / sprite->columns;
                float frameHeight = (float)sprite->texture.height / sprite->rows;
                float sourceWidth = sprite->flipX ? -frameWidth : frameWidth;
                
                Rectangle source = {
                    sprite->currentFrame * frameWidth,
                    sprite->currentRow * frameHeight,
                    sourceWidth,
                    frameHeight
                };

                // Dimensiones del sprite sin interferir con el sistema de colisiones
                // Centramos el sprite horizontalmente respecto a la hitbox
                float offsetX = (size.width - VISUAL_WIDTH) / 2.0f;
                
                // Alineamos abajo (los pies coinciden)
                float offsetY = (size.height - VISUAL_HEIGHT) + 3.0f;

                Rectangle dest = {
                    pos.x + offsetX,
                    pos.y + offsetY,
                    VISUAL_WIDTH,
                    VISUAL_HEIGHT
                };
                // ---------------------------------

                DrawTexturePro(sprite->texture, source, dest, Vector2{0,0}, 0.0f, WHITE);
            } else {
                // --- FALLBACK ---
                auto& render = view.get<RenderRect>(entity);
                Color playerColor = onGround.value ? GREEN : render.color;
                if (registry.all_of<Invulnerable>(entity)) {
                    auto& invuln = registry.get<Invulnerable>(entity);
                    if (static_cast<int>(invuln.remaining * 10.0f) % 2 == 0) {
                        playerColor = ColorAlpha(playerColor, 0.3f);
                    }
                }
                DrawRectangle((int)pos.x, (int)pos.y, (int)size.width, (int)size.height, playerColor);
                DrawRectangleLines((int)pos.x, (int)pos.y, (int)size.width, (int)size.height, BLACK);
            }
        }
    }
    
    // ===== RENDERIZAR COLLIDERS (DEBUG) =====
    void renderColliders(entt::registry& registry) {
        // Colisionadores de bloques (cajas)
        auto blockView = registry.view<Block, Position, Size>();
        for (auto entity : blockView) {
            auto& block = blockView.get<Block>(entity);
            if (!block.active) continue;
            
            auto& pos = blockView.get<Position>(entity);
            auto& size = blockView.get<Size>(entity);
            
            DrawRectangleLines(
                static_cast<int>(pos.x), 
                static_cast<int>(pos.y),
                static_cast<int>(size.width), 
                static_cast<int>(size.height),
                YELLOW
            );
        }
        
        // Colisionadores de enemigos (círculos)
        auto enemyView = registry.view<Enemy, Position, RenderCircle>();
        for (auto entity : enemyView) {
            auto& pos = enemyView.get<Position>(entity);
            auto& circle = enemyView.get<RenderCircle>(entity);
            
            DrawCircleLines(
                static_cast<int>(pos.x), 
                static_cast<int>(pos.y),
                circle.radius,
                YELLOW
            );
        }
        
        // Colisionador del jugador
        auto playerView = registry.view<Player, Position, Size>();
        for (auto entity : playerView) {
            auto& pos = playerView.get<Position>(entity);
            auto& size = playerView.get<Size>(entity);
            
            DrawRectangleLines(
                static_cast<int>(pos.x), 
                static_cast<int>(pos.y),
                static_cast<int>(size.width), 
                static_cast<int>(size.height),
                YELLOW
            );
        }
    }
};

