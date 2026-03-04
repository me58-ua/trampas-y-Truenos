#pragma once

#include <entt.hpp>
#include <vector>

extern "C" {
    #include <raylib.h>
}

#include "../Components/Transform.hpp"
#include "../Components/Physics.hpp"
#include "../Components/Gameplay.hpp"
#include "../Components/Collision.hpp"

// Sistema de colisiones completo (jugador vs bloques)
class CollisionSystem {
public:
    CollisionSystem() = default;
    
    void update(entt::registry& registry) {
        // ===== COLISIONES JUGADOR VS BLOQUES =====
        
        auto playerView = registry.view<Player, Position, Size, Velocity, OnGround>();
        auto blockView = registry.view<Block, Position, Size>();
        
        for (auto playerEntity : playerView) {
            auto& playerPos = playerView.get<Position>(playerEntity);
            auto& playerSize = playerView.get<Size>(playerEntity);
            auto& playerVel = playerView.get<Velocity>(playerEntity);
            auto& onGround = playerView.get<OnGround>(playerEntity);
            
            // Rectángulo del jugador
            Rectangle playerRect = {
                playerPos.x, 
                playerPos.y, 
                playerSize.width, 
                playerSize.height
            };
            
            // Rectángulo para detectar si está tocando el suelo
            // (un área pequeña en los "pies" del jugador)
            Rectangle checkGroundRect = {
                playerPos.x + 2, 
                playerPos.y + playerSize.height - 2, 
                playerSize.width - 4, 
                4
            };
            
            bool stillOnGround = false;
            
            // Iterar sobre todos los bloques
            for (auto blockEntity : blockView) {
                auto& block = blockView.get<Block>(blockEntity);
                if (!block.active) continue;
                
                auto& blockPos = blockView.get<Position>(blockEntity);
                auto& blockSize = blockView.get<Size>(blockEntity);
                
                Rectangle blockRect = {
                    blockPos.x, 
                    blockPos.y, 
                    blockSize.width, 
                    blockSize.height
                };
                
                // ===== PASO 1: Verificar si está tocando la superficie del bloque =====
                // Crear un rectángulo en la parte superior del bloque
                Rectangle blockTop = {
                    blockRect.x, 
                    blockRect.y - 2, 
                    blockRect.width, 
                    4
                };
                
                if (CheckCollisionRecs(checkGroundRect, blockTop) && playerVel.y >= -10) {
                    stillOnGround = true;
                    playerPos.y = blockRect.y - playerSize.height;
                    playerVel.y = 0;
                    
                    // Actualizar Jumping si existe
                    if (registry.all_of<Jumping>(playerEntity)) {
                        registry.get<Jumping>(playerEntity).value = false;
                    }
                }
                
                // ===== PASO 2: Resolver colisiones generales =====
                if (CheckCollisionRecs(playerRect, blockRect)) {
                    // Calcular overlaps desde cada lado
                    float overlapLeft = (playerPos.x + playerSize.width) - blockRect.x;
                    float overlapRight = (blockRect.x + blockRect.width) - playerPos.x;
                    float overlapTop = (playerPos.y + playerSize.height) - blockRect.y;
                    float overlapBottom = (blockRect.y + blockRect.height) - playerPos.y;
                    
                    // Encontrar el overlap mínimo (la dirección desde donde viene)
                    float minOverlap = overlapTop;
                    int side = 0; // 0=arriba, 1=abajo, 2=izquierda, 3=derecha
                    
                    if (overlapBottom < minOverlap) { 
                        minOverlap = overlapBottom; 
                        side = 1; 
                    }
                    if (overlapLeft < minOverlap) { 
                        minOverlap = overlapLeft; 
                        side = 2; 
                    }
                    if (overlapRight < minOverlap) { 
                        minOverlap = overlapRight; 
                        side = 3; 
                    }
                    
                    // Resolver colisión según el lado
                    if (side == 0 && playerVel.y >= 0) {
                        // Aterrizando desde arriba
                        playerPos.y = blockRect.y - playerSize.height;
                        playerVel.y = 0;
                        stillOnGround = true;
                        
                        if (registry.all_of<Jumping>(playerEntity)) {
                            registry.get<Jumping>(playerEntity).value = false;
                        }
                    }
                    else if (side == 1 && playerVel.y < 0) {
                        // Golpea la cabeza contra el bloque
                        playerPos.y = blockRect.y + blockRect.height;
                        playerVel.y = 50.0f; // Pequeño rebote hacia abajo
                    }
                    else if (side == 2) {
                        // Colisión por la izquierda
                        playerPos.x = blockRect.x - playerSize.width;
                        playerVel.x = 0;
                    }
                    else if (side == 3) {
                        // Colisión por la derecha
                        playerPos.x = blockRect.x + blockRect.width;
                        playerVel.x = 0;
                    }
                    
                    // Actualizar rectángulo del jugador después de resolver
                    playerRect = {
                        playerPos.x, 
                        playerPos.y, 
                        playerSize.width, 
                        playerSize.height
                    };
                }
            }
            
            // Actualizar estado de OnGround
            onGround.value = stillOnGround;
        }
    }
};
