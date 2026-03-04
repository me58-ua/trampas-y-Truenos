#pragma once

#include <entt.hpp>

extern "C" {
    #include <raylib.h>
}

#include "../Components/Transform.hpp"
#include "../Components/Physics.hpp"
#include "../Components/Gameplay.hpp"
#include "AudioSystem.hpp"

// Sistema que captura el input y actualiza componentes de velocidad
class InputSystem {

private:
    // Para detectar "press" del stick (evitar repetición por frame)
    static inline bool stickUpWasPressed = false;
    static inline bool stickDownWasPressed = false;
    static inline bool stickLeftWasPressed = false;
    static inline bool stickRightWasPressed = false;


public:
    InputSystem() = default;

    // Deadzone para el stick analógico
    static constexpr float STICK_DEADZONE = 0.5f;
    // ===== ACCIONES DE UI (estáticas) =====
    
    static bool isConfirmPressed() {
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) return true;
        if (IsGamepadAvailable(0)) {
            if (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN)) return true; // A
        }
        return false;
    }
    
    static bool isCancelPressed() {
        if (IsKeyPressed(KEY_ESCAPE)) return true;
        if (IsGamepadAvailable(0)) {
            if (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_RIGHT)) return true; // B
        }
        return false;
    }
    
    static bool isUpPressed() {
        if (IsKeyPressed(KEY_UP)) return true;
        if (IsGamepadAvailable(0)) {
            if (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_LEFT_FACE_UP)) return true;
            
            // Stick izquierdo con detección de "press"
            float axisY = GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_Y);
            if (axisY < -STICK_DEADZONE) {
                if (!stickUpWasPressed) {
                    stickUpWasPressed = true;
                    return true;
                }
            } else {
                stickUpWasPressed = false;
            }
        }
        return false;
    }
    
    static bool isDownPressed() {
        if (IsKeyPressed(KEY_DOWN)) return true;
        if (IsGamepadAvailable(0)) {
            if (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_LEFT_FACE_DOWN)) return true;
            
            float axisY = GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_Y);
            if (axisY > STICK_DEADZONE) {
                if (!stickDownWasPressed) {
                    stickDownWasPressed = true;
                    return true;
                }
            } else {
                stickDownWasPressed = false;
            }
        }
        return false;
    }
    
    static bool isLeftPressed() {
        if (IsKeyPressed(KEY_LEFT)) return true;
        if (IsGamepadAvailable(0)) {
            if (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_LEFT_FACE_LEFT)) return true;
            
            float axisX = GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_X);
            if (axisX < -STICK_DEADZONE) {
                if (!stickLeftWasPressed) {
                    stickLeftWasPressed = true;
                    return true;
                }
            } else {
                stickLeftWasPressed = false;
            }
        }
        return false;
    }
    
    static bool isRightPressed() {
        if (IsKeyPressed(KEY_RIGHT)) return true;
        if (IsGamepadAvailable(0)) {
            if (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_LEFT_FACE_RIGHT)) return true;
            
            float axisX = GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_X);
            if (axisX > STICK_DEADZONE) {
                if (!stickRightWasPressed) {
                    stickRightWasPressed = true;
                    return true;
                }
            } else {
                stickRightWasPressed = false;
            }
        }
        return false;
    }
    
    static bool isAnyPressed() {
        if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER)) return true;
        if (IsGamepadAvailable(0)) {
            if (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN) ||
                IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_RIGHT) ||
                IsGamepadButtonPressed(0, GAMEPAD_BUTTON_MIDDLE_RIGHT)) return true;
        }
        return false;
    }
    
    // ===== MÉTODO UPDATE PARA ECS (movimiento del jugador) =====
    
    void update(entt::registry& registry, float deltaTime) {
        // Buscar el jugador
        auto view = registry.view<Player, Velocity, HorizontalSpeed, JumpForce, OnGround>();
        
        for (auto entity : view) {
            auto& vel = view.get<Velocity>(entity);
            auto& hSpeed = view.get<HorizontalSpeed>(entity);
            auto& jumpForce = view.get<JumpForce>(entity);
            auto& onGround = view.get<OnGround>(entity);
            
            // Reset velocidad horizontal
            vel.x = 0.0f;
            
            // ===== MOVIMIENTO HORIZONTAL =====
            
            // Teclado
            if (IsKeyDown(KEY_RIGHT)) {
                vel.x = hSpeed.value * deltaTime;
            }
            else if (IsKeyDown(KEY_LEFT)) {
                vel.x = -hSpeed.value * deltaTime;
            }
            
            // Gamepad (stick izquierdo)
            if (IsGamepadAvailable(0)) {
                float axisValue = GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_X);
                const float deadzone = 0.2f;
                
                if (axisValue > deadzone) {
                    vel.x = hSpeed.value * deltaTime;
                }
                else if (axisValue < -deadzone) {
                    vel.x = -hSpeed.value * deltaTime;
                }
            }
            
            // ===== SALTO =====
            
            // Teclado
            if (IsKeyPressed(KEY_SPACE) && onGround.value) {
                vel.y = jumpForce.value;
                onGround.value = false;
                
                // Actualizar componente Jumping si existe
                if (registry.all_of<Jumping>(entity)) {
                    registry.get<Jumping>(entity).value = true;
                }
                
                AudioSystem::getInstance().playJump();
            }
            
            // Gamepad (botón A / RIGHT_FACE_DOWN)
            if (IsGamepadAvailable(0)) {
                if (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN) && onGround.value) {
                    vel.y = jumpForce.value;
                    onGround.value = false;
                    
                    if (registry.all_of<Jumping>(entity)) {
                        registry.get<Jumping>(entity).value = true;
                    }

                    AudioSystem::getInstance().playJump();
                }
            }
        }
    }
};
