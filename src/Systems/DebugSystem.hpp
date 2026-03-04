#pragma once

#include <entt.hpp>

extern "C" {
    #include <raylib.h>
}

#include "../Components/Transform.hpp"
#include "../Components/Physics.hpp"
#include "../Components/Gameplay.hpp"

// Sistema para renderizar información de debug
class DebugSystem {
public:
    DebugSystem() = default;
    
    void render(entt::registry& registry) {
        // Fondo semi-transparente para el panel de debug
        int panelWidth = 200;
        int panelHeight = 200;
        int panelX = 10; // esquina izquierda con margen
        int panelY = GetScreenHeight() - panelHeight - 100;

        // Fondo más transparente para ver mejor la escena detrás
        DrawRectangle(panelX, panelY, panelWidth, panelHeight, ColorAlpha(BLACK, 0.5f));
        DrawRectangleLines(panelX, panelY, panelWidth, panelHeight, YELLOW);
        
        // Título del panel
        DrawText("DEBUG INFO", panelX + 10, panelY + 5, 16, YELLOW);
        
        renderPlayerInfo(registry, panelX + 10, panelY + 30);
        renderEntityCount(registry, panelX + 10, panelY + 96);
        renderFPS();
    }
    
private:
    void renderPlayerInfo(entt::registry& registry, int startX, int startY) {
        auto view = registry.view<Player, Position, Velocity, OnGround>();
        
        if (view.begin() == view.end()) {
            DrawText("No Player", startX, startY, 14, RED);
            return;
        }
        
        auto entity = *view.begin();
        auto& pos = view.get<Position>(entity);
        auto& vel = view.get<Velocity>(entity);
        auto& onGround = view.get<OnGround>(entity);
        
        int yOffset = startY;
        int lineHeight = 18;
        int fontSize = 14;
        
        // Posición
        DrawText(
            TextFormat("Pos: (%.0f, %.0f)", pos.x, pos.y),
            startX, yOffset, fontSize, WHITE
        );
        yOffset += lineHeight;
        
        // Velocidad
        DrawText(
            TextFormat("Vel: (%.0f, %.0f)", vel.x, vel.y),
            startX, yOffset, fontSize, WHITE
        );
        yOffset += lineHeight;
        
        // Estado en suelo
        Color groundColor = onGround.value ? GREEN : RED;
        DrawText(
            TextFormat("Ground: %s", onGround.value ? "SI" : "NO"),
            startX, yOffset, fontSize, groundColor
        );
    }
    
    void renderEntityCount(entt::registry& registry, int startX, int startY) {
        int yOffset = startY;
        int lineHeight = 15;
        int fontSize = 12;
        
        // Contar entidades
        auto playerView = registry.view<Player>();
        auto blockView = registry.view<Block>();
        auto enemyView = registry.view<Enemy>();
        
        int playerCount = std::distance(playerView.begin(), playerView.end());
        int blockCount = std::distance(blockView.begin(), blockView.end());
        int enemyCount = std::distance(enemyView.begin(), enemyView.end());
        
        // Contar todas las entidades vivas
        auto& storage = registry.storage<entt::entity>();
        int totalEntities = static_cast<int>(storage.size());
        
        DrawText(
            TextFormat("Total: %d", totalEntities),
            startX, yOffset, fontSize, LIGHTGRAY
        );
        yOffset += lineHeight;
        
        DrawText(
            TextFormat("Players: %d", playerCount),
            startX, yOffset, fontSize, LIGHTGRAY
        );
        yOffset += lineHeight;
        
        DrawText(
            TextFormat("Blocks: %d", blockCount),
            startX, yOffset, fontSize, LIGHTGRAY
        );
        yOffset += lineHeight;
        
        DrawText(
            TextFormat("Enemies: %d", enemyCount),
            startX, yOffset, fontSize, LIGHTGRAY
        );
        yOffset += lineHeight;
        
        // Mostrar velocidad del juego
        auto gameSpeedView = registry.view<GameSpeed>();
        for (auto entity : gameSpeedView) {
            auto& gameSpeed = gameSpeedView.get<GameSpeed>(entity);
            Color speedColor = GREEN;
            if (gameSpeed.multiplier >= 2.3f) speedColor = RED;
            else if (gameSpeed.multiplier >= 2.0f) speedColor = ORANGE;
            else if (gameSpeed.multiplier >= 1.7f) speedColor = YELLOW;
            
            DrawText(
                TextFormat("Velocidad: %.2fx", gameSpeed.multiplier),
                startX, yOffset, fontSize, speedColor
            );
            yOffset += lineHeight;
            break;
        }

        // Mostrar vidas y multiplicador (si existe jugador)
        auto pview = registry.view<Player>();
        if (pview.begin() != pview.end()) {
            entt::entity player = *pview.begin();
            if (registry.all_of<Lives>(player)) {
                auto &l = registry.get<Lives>(player);
                DrawText(
                    TextFormat("Lives: %d", l.value),
                    startX, yOffset, fontSize, LIGHTGRAY
                );
                yOffset += lineHeight;
            }

            if (registry.all_of<ScoreMultiplier>(player)) {
                auto &sm = registry.get<ScoreMultiplier>(player);
                DrawText(
                    TextFormat("Multiplier: x%.0f (%.1fs)", sm.multiplier, sm.remaining),
                    startX, yOffset, fontSize, LIGHTGRAY
                );
                yOffset += lineHeight;
            } else {
                DrawText(
                    TextFormat("Multiplier: x1"),
                    startX, yOffset, fontSize, LIGHTGRAY
                );
                yOffset += lineHeight;
            }
        }
    }
    
    void renderFPS() {
        // FPS en la esquina superior derecha del panel
        int fps = GetFPS();
        Color fpsColor = GREEN;
        if (fps < 30) fpsColor = RED;
        else if (fps < 50) fpsColor = ORANGE;
        
        DrawText(
            TextFormat("FPS: %d", fps),
            GetScreenWidth() - 90,
            GetScreenHeight() - 30,
            16,
            fpsColor
        );
    }
};
