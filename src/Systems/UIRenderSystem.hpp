#pragma once

#include <entt.hpp>

extern "C" {
    #include <raylib.h>
}

#include "../Components/Gameplay.hpp"
#include "../i18n.hpp"

// Sistema para renderizar UI (timer, score, etc.)
class UIRenderSystem {
public:
    UIRenderSystem() = default;
    void setHeartTextures(Texture2D full, Texture2D empty) {
        m_heartFull = full;
        m_heartEmpty = empty;
        m_hasHeartTextures = true;
    }
    
    void render(entt::registry& registry) {
        renderTimer(registry);
        renderScore(registry);
        renderHearts(registry);
        renderShieldBar(registry); 
    }
    
private:
    void renderTimer(entt::registry& registry) {
        auto view = registry.view<GameTimer>();
        
        for (auto entity : view) {
            auto& timer = view.get<GameTimer>(entity);
            
            // Renderizar timer en la esquina superior DERECHA
            const char* timeText = TextFormat(_("Tiempo: %.1f"), timer.remaining);
            int textWidth = MeasureText(timeText, 30);
            int posX = (GetScreenWidth() - textWidth) - 20;
            
            // Color según tiempo restante
            Color timerColor = WHITE;
            if (timer.remaining < 10.0f) {
                timerColor = RED;
            } else if (timer.remaining < 20.0f) {
                timerColor = ORANGE;
            }
            
            DrawText(timeText, posX, 20, 30, timerColor);
        }
    }
    
    void renderScore(entt::registry& registry) {
        auto view = registry.view<Score>();
        
        for (auto entity : view) {
            auto& score = view.get<Score>(entity);
            
            // Renderizar score en la esquina superior IZQUIERDA
            const char* scoreText = TextFormat(_("Puntos: %d"), score.value);
            int textWidth = MeasureText(scoreText, 25);

            DrawText(scoreText, 20, 20, 25, YELLOW);
        }
    }
    
    void renderSpeedMultiplier(entt::registry& registry) {
        auto view = registry.view<GameSpeed>();
        
        for (auto entity : view) {
            auto& gameSpeed = view.get<GameSpeed>(entity);
            
            // Renderizar velocidad justo debajo del score
            const char* speedText = TextFormat("Velocidad: %.1fx", gameSpeed.multiplier);
            
            // Color según la velocidad (más rojo = más rápido)
            Color speedColor = WHITE;
            if (gameSpeed.multiplier >= 2.5f) {
                speedColor = RED;
            } else if (gameSpeed.multiplier >= 2.0f) {
                speedColor = ORANGE;
            } else if (gameSpeed.multiplier >= 1.5f) {
                speedColor = YELLOW;
            } else {
                speedColor = GREEN;
            }
            
            DrawText(speedText, 20, 50, 20, speedColor);
        }
    }

    void renderHearts(entt::registry& registry) {
        auto playerView = registry.view<Player, Lives>();
        
        if (playerView.begin() == playerView.end()) {
            return; // No hay jugador
        }
        
        auto playerEntity = *playerView.begin();
        auto& lives = registry.get<Lives>(playerEntity);
        
        // Configuración de renderizado
        const int maxHearts = 5;
        const int heartSize = 20;
        const int heartSpacing = 8;

        // Posición: superior IZQUIERDA, debajo del score
        const int startX = 20; // Alineado con el score
        const int startY = 55; // Debajo del score
        
        // Verificar si el jugador es invulnerable (para efecto de parpadeo)
        bool isInvulnerable = registry.all_of<Invulnerable>(playerEntity);
        float invulnTime = 0.0f;
        if (isInvulnerable) {
            invulnTime = registry.get<Invulnerable>(playerEntity).remaining;
        }
        
        // Renderizar los 5 corazones
        for (int i = 0; i < maxHearts; i++) {
            int x = startX + i * (heartSize + heartSpacing);
            int y = startY;
            
            if (i < lives.value) {
                // Corazón lleno (vida activa)
                bool drawVisible = true;
                if (isInvulnerable) {
                    // Blink effect: toggle visibility during invulnerability
                    float blinkSpeed = 8.0f; // blinks per second
                    // Use remaining time to create a simple blinking pattern
                    drawVisible = (static_cast<int>(invulnTime * blinkSpeed) % 2) == 0;
                }

                if (drawVisible) {
                    if (m_hasHeartTextures && m_heartFull.id != 0) {
                        Rectangle src = { 0.0f, 0.0f, (float)m_heartFull.width, (float)m_heartFull.height };
                        Rectangle dst = { (float)x, (float)y, (float)heartSize, (float)heartSize };
                        DrawTexturePro(m_heartFull, src, dst, Vector2{0,0}, 0.0f, WHITE);
                    } else {
                        // Fallback rectangle (red)
                        DrawRectangle(x, y, heartSize, heartSize, RED);
                        DrawRectangleLines(x, y, heartSize, heartSize, DARKGRAY);
                    }
                }
            } else {
                // Corazón vacío (vida perdida)
                if (m_hasHeartTextures && m_heartEmpty.id != 0) {
                    Rectangle src = { 0.0f, 0.0f, (float)m_heartEmpty.width, (float)m_heartEmpty.height };
                    Rectangle dst = { (float)x, (float)y, (float)heartSize, (float)heartSize };
                    DrawTexturePro(m_heartEmpty, src, dst, Vector2{0,0}, 0.0f, WHITE);
                } else {
                    DrawRectangle(x, y, heartSize, heartSize, ColorAlpha(GRAY, 0.3f));
                    DrawRectangleLines(x, y, heartSize, heartSize, DARKGRAY);
                }
            }
        }
    }

    void renderShieldBar(entt::registry& registry) {
        auto playerView = registry.view<Player, Shield>();
        if (playerView.begin() == playerView.end()) return;

        static float visualProgress = 1.0f;

        auto playerEntity = *playerView.begin();
        auto& shield = registry.get<Shield>(playerEntity);

        const int barWidth  = 250;
        const int barHeight = 20;
        const int margin    = 20;

        const int barX = (GetScreenWidth() - barWidth) / 2;
        const int barY = GetScreenHeight() - barHeight - margin;

        // progreso real
        float progress = shield.remaining / 5.0f;
        if (progress < 0.0f) progress = 0.0f;
        if (progress > 1.0f) progress = 1.0f;

        float smoothSpeed = 0.10f; 
        visualProgress = visualProgress + (progress - visualProgress) * smoothSpeed;

        if (visualProgress < 0.0f) visualProgress = 0.0f;
        if (visualProgress > 1.0f) visualProgress = 1.0f;

        int progressWidth = (int)(barWidth * visualProgress);
        if (progressWidth < 0) progressWidth = 0;
        if (progressWidth > barWidth) progressWidth = barWidth;

        // fondo
        DrawRectangle(barX, barY, barWidth, barHeight, ColorAlpha(BLACK, 0.7f));

        if (progressWidth > 0) {
            for (int i = 0; i < progressWidth; i++) {
                float t = (float)i / progressWidth;
                Color c = {50, (unsigned char)(100 + t * 100), 255, 255};
                DrawRectangle(barX + i, barY, 1, barHeight, c);
            }
            DrawRectangle(barX + progressWidth - 5, barY, 5, barHeight, ColorAlpha(SKYBLUE, 0.8f));
        }

        DrawRectangleLines(barX, barY, barWidth, barHeight, WHITE);
        DrawRectangleLines(barX + 2, barY + 2, barWidth - 4, barHeight - 4, ColorAlpha(BLUE, 0.6f));

        const char* shieldText = TextFormat(_("ESCUDO: %.1fs"), shield.remaining);
        int textWidth = MeasureText(shieldText, 16);
        int textX = barX + (barWidth - textWidth) / 2;
        int textY = barY - 20;

        DrawText(shieldText, textX + 1, textY + 1, 16, ColorAlpha(BLACK, 0.7f));
        DrawText(shieldText, textX, textY, 16, SKYBLUE);

        if (progressWidth > 0) {
            int circleX = barX + progressWidth;
            int circleY = barY + barHeight / 2;

            if (circleX < barX) circleX = barX;
            if (circleX > barX + barWidth) circleX = barX + barWidth;

            DrawCircle(circleX, circleY, 3, WHITE);
            DrawCircle(circleX, circleY, 1, SKYBLUE);
        }
    }



    
private:
    Texture2D m_heartFull{};
    Texture2D m_heartEmpty{};
    bool m_hasHeartTextures = false;
};
