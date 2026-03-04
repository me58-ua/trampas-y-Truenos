#pragma once

#include "GameState.hpp"
#include "GameOverState.hpp"
#include "../Core/StateMachine.hpp"

#include <entt.hpp>

extern "C" {
    #include <raylib.h>
}

// Componentes
#include "../Components/Transform.hpp"
#include "../Components/Physics.hpp"
#include "../Components/Rendering.hpp"
#include "../Components/Gameplay.hpp"
#include "../Components/BlockGeneration.hpp"

// Sistemas
#include "../Systems/InputSystem.hpp"
#include "../Systems/PhysicsSystem.hpp"
#include "../Systems/CollisionSystem.hpp"
#include "../Systems/ScrollSystem.hpp"
#include "../Systems/BlockSpawnSystem.hpp"
#include "../Systems/EnemySpawnSystem.hpp"
#include "../Systems/EnemyMovementSystem.hpp"
#include "../Systems/PlayerEnemyCollisionSystem.hpp"
#include "../Systems/SpikeCollisionSystem.hpp"
#include "../Systems/CleanupSystem.hpp"
#include "../Systems/PowerUpSystem.hpp"
#include "../Systems/ScoreSystem.hpp"
#include "../Systems/RenderSystem.hpp"
#include "../Systems/UIRenderSystem.hpp"
#include "../Systems/DebugSystem.hpp"

class MainGameState : public GameState {
public:
    MainGameState();
    ~MainGameState();
    
    void init() override;
    void handleInput() override;
    void update(float deltaTime) override;
    void render() override;
    void pause() {}
    void resume() {}
    
private:
    // ===== ECS CORE =====
    entt::registry registry;
    
    // Entidades importantes
    entt::entity playerEntity;
    entt::entity configEntity;
    entt::entity gameManagerEntity;
    
    // ===== SISTEMAS =====
    InputSystem inputSystem;
    PhysicsSystem physicsSystem;
    CollisionSystem collisionSystem;
    ScrollSystem scrollSystem;
    BlockSpawnSystem blockSpawnSystem;
    EnemySpawnSystem enemySpawnSystem;
    EnemyMovementSystem enemyMovementSystem;
    PowerUpSystem powerUpSystem;
    ScoreSystem scoreSystem;
    PlayerEnemyCollisionSystem playerEnemyCollisionSystem;
    SpikeCollisionSystem spikeCollisionSystem;
    CleanupSystem cleanupSystem;
    RenderSystem renderSystem;
    UIRenderSystem uiRenderSystem;
    DebugSystem debugSystem;
    
    // ===== ESTADO DEL JUEGO =====
    bool gameActive = false;
    bool showWelcome = true;
    
    // UI
    Rectangle startButton;
    bool buttonHovered = false;
    Texture2D m_charTexture;
    Texture2D bgSky;
    Texture2D bgWall;
    Texture2D lightning1;
    Texture2D lightning2;
    Texture2D m_blockTextureA;
    Texture2D m_blockTextureB;
    Texture2D m_spikeTopTexture;
    Texture2D m_spikeLowerTexture;
    Texture2D m_powerCoinTexture;
    Texture2D m_powerLiveTexture;
    Texture2D m_powerTimeTexture;
    Texture2D m_powerInvTexture;
    Texture2D m_powerLiveEmptyTexture;
    
    // Debug
    bool showDebugInfo = false;
    
    // Referencia al bloque inicial (para no poner enemigos)
    entt::entity initialBlockEntity = entt::null;
    
    // ===== MÉTODOS PRIVADOS =====
    void initWelcomeScreen();
    void initGameplay();
    void checkGameOver();
    void updateScore(float deltaTime);

    bool isPaused = false;
};
