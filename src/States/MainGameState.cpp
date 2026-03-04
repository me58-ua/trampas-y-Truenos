#include "MainGameState.hpp"
#include "../Core/StateMachine.hpp"
#include "../Systems/AudioSystem.hpp"
#include "../i18n.hpp"
#include <iostream>
#include <string>

extern "C" {
    #include <raylib.h>
}

MainGameState::MainGameState() : m_charTexture{0}, bgSky{0}, bgWall{0}, lightning1{0}, lightning2{0}, m_blockTextureA{}, m_blockTextureB{}, m_spikeTopTexture{}, m_spikeLowerTexture{}, m_powerCoinTexture{}, m_powerLiveTexture{}, m_powerLiveEmptyTexture{}, m_powerTimeTexture{}, m_powerInvTexture{} {
    std::cout << "[MainGameState] Creado" << std::endl;
}

MainGameState::~MainGameState() {
    UnloadTexture(m_charTexture);
    UnloadTexture(bgSky);
    UnloadTexture(bgWall);
    UnloadTexture(lightning1);
    UnloadTexture(lightning2);
        // Unload block textures if loaded
        if (m_blockTextureA.id != 0) UnloadTexture(m_blockTextureA);
        if (m_blockTextureB.id != 0) UnloadTexture(m_blockTextureB);    if (m_spikeTopTexture.id != 0) UnloadTexture(m_spikeTopTexture);
    if (m_spikeLowerTexture.id != 0) UnloadTexture(m_spikeLowerTexture);    if (m_powerCoinTexture.id != 0) UnloadTexture(m_powerCoinTexture);
    if (m_powerLiveTexture.id != 0) UnloadTexture(m_powerLiveTexture);
    if (m_powerLiveEmptyTexture.id != 0) UnloadTexture(m_powerLiveEmptyTexture);
    if (m_powerTimeTexture.id != 0) UnloadTexture(m_powerTimeTexture);
    if (m_powerInvTexture.id != 0) UnloadTexture(m_powerInvTexture);
    std::cout << "[MainGameState] Destruido y recursos liberados" << std::endl;
}

void MainGameState::init() {
    std::cout << "[MainGameState] Inicializando..." << std::endl;

    if (m_charTexture.id == 0) {
        m_charTexture = LoadTexture("assets/sprites/sprite_character.png");
    }
    if (bgSky.id == 0) bgSky = LoadTexture("assets/sprites/bg_sky_alone.png");
    if (bgWall.id == 0) bgWall = LoadTexture("assets/sprites/bg_tileable-wall.png");
    if (lightning1.id == 0) lightning1 = LoadTexture("assets/sprites/lightning_1.png");
    if (lightning2.id == 0) lightning2 = LoadTexture("assets/sprites/lightning_2.png");
    
    // --- Inicializar sistemas con texturas ---
    renderSystem.init(bgSky, bgWall, lightning1, lightning2);
    enemySpawnSystem.setTexture(m_charTexture); // Usamos el mismo spritesheet para enemigos

        // Load the two block tile textures
        if (m_blockTextureA.id == 0) m_blockTextureA = LoadTexture("assets/sprites/bg_block_1.png");
        if (m_blockTextureB.id == 0) m_blockTextureB = LoadTexture("assets/sprites/bg_block_2.png");

        // Load spike textures
        if (m_spikeTopTexture.id == 0) m_spikeTopTexture = LoadTexture("assets/sprites/spike-top.png");
        if (m_spikeLowerTexture.id == 0) m_spikeLowerTexture = LoadTexture("assets/sprites/spike-lower.png");

        // Load power-up sprites
        if (m_powerCoinTexture.id == 0) m_powerCoinTexture = LoadTexture("assets/sprites/power_coin.png");
        if (m_powerLiveTexture.id == 0) m_powerLiveTexture = LoadTexture("assets/sprites/power_live.png");
            if (m_powerLiveEmptyTexture.id == 0) m_powerLiveEmptyTexture = LoadTexture("assets/sprites/power_live_empty.png");
        if (m_powerTimeTexture.id == 0) m_powerTimeTexture = LoadTexture("assets/sprites/power_time.png");
        if (m_powerInvTexture.id == 0) m_powerInvTexture = LoadTexture("assets/sprites/power_invensible.png");

        // Provide the block spawn system with the two block textures (50/50 pick)
        blockSpawnSystem.setBlockTextures(m_blockTextureA, m_blockTextureB);
        // Provide spike textures to the block spawn system
        blockSpawnSystem.setSpikeTextures(m_spikeTopTexture, m_spikeLowerTexture);
        // Provide power-up textures so spawned power-ups get their sprite
        blockSpawnSystem.setPowerupTextures(m_powerCoinTexture, m_powerLiveTexture, m_powerTimeTexture, m_powerInvTexture);
        // Also give the renderer direct access to the power-up textures as a fallback
        renderSystem.setPowerupTextures(m_powerCoinTexture, m_powerLiveTexture, m_powerTimeTexture, m_powerInvTexture);
        // Provide UI heart textures (full/empty)
        uiRenderSystem.setHeartTextures(m_powerLiveTexture, m_powerLiveEmptyTexture);
    
    // Limpiar registry por si hay datos antiguos
    registry.clear();
    
    // Crear entidades base
    configEntity = registry.create();
    registry.emplace<BlockSpawnConfig>(configEntity, GetScreenWidth(), GetScreenHeight());
    registry.emplace<EnemySpawnConfig>(configEntity, 0.5f);
    
    // Crear entidad de gestión de juego (timer, score)
    gameManagerEntity = registry.create();
    registry.emplace<GameTimer>(gameManagerEntity, 30.0f);
    registry.emplace<Score>(gameManagerEntity, 0);
    registry.emplace<GameSpeed>(gameManagerEntity, 1.5f, 2.5f, 0.03f);
    
    // Inicializar variables de estado
    playerEntity = entt::null;
    initialBlockEntity = entt::null;
    
    // Inicializar pantalla de bienvenida (NO iniciar gameplay aún)
    initGameplay();
    
    std::cout << "[MainGameState] Inicializado correctamente" << std::endl;
}


void MainGameState::initGameplay() {
    std::cout << "[MainGameState] Iniciando gameplay..." << std::endl;

    // ===== LIMPIAR ENTIDADES EXISTENTES =====
    
    // Primero destruir bloques
    {
        auto view = registry.view<Block>();
        std::vector<entt::entity> toDestroy;
        for (auto entity : view) {
            toDestroy.push_back(entity);
        }
        for (auto entity : toDestroy) {
            if (registry.valid(entity)) {
                registry.destroy(entity);
            }
        }
    }
    
    // Destruir enemigos
    {
        auto view = registry.view<Enemy>();
        std::vector<entt::entity> toDestroy;
        for (auto entity : view) {
            toDestroy.push_back(entity);
        }
        for (auto entity : toDestroy) {
            if (registry.valid(entity)) {
                registry.destroy(entity);
            }
        }
    }
    
    // Destruir jugador si existe
    if (registry.valid(playerEntity)) {
        registry.destroy(playerEntity);
        playerEntity = entt::null;
    }
    
    initialBlockEntity = entt::null;
    
    // ===== REINICIAR TIMER Y SCORE =====
    auto& timer = registry.get<GameTimer>(gameManagerEntity);
    timer.remaining = 30.0f;
    
    auto& score = registry.get<Score>(gameManagerEntity);
    score.value = 0;
    
    // ===== INICIALIZAR BLOQUES =====
    blockSpawnSystem.init(registry, configEntity);
    
    // << "[MainGameState] Bloques inicializados" << std::endl;
    
    // ===== BUSCAR BLOQUE MÁS BAJO =====
    float lowestY = -999999.0f;
    entt::entity lowestBlock = entt::null;
    
    auto blockView = registry.view<Block, Position, Size>();
    for (auto entity : blockView) {
        auto& block = blockView.get<Block>(entity);
        if (!block.active) continue;
        
        auto& pos = blockView.get<Position>(entity);
        if (pos.y > lowestY) {
            lowestY = pos.y;
            lowestBlock = entity;
        }
    }
    
    // ===== CREAR JUGADOR =====
    playerEntity = registry.create();
    registry.emplace<Player>(playerEntity);
    
    if (lowestBlock != entt::null && registry.valid(lowestBlock)) {
        auto& blockPos = registry.get<Position>(lowestBlock);
        auto& blockSize = registry.get<Size>(lowestBlock);
        
        float playerX = blockPos.x + (blockSize.width - 20.0f) / 2.0f;
        float playerY = blockPos.y - 50.0f;
        
        registry.emplace<Position>(playerEntity, playerX, playerY);
        initialBlockEntity = lowestBlock;
        
        std::cout << "[MainGameState] Jugador en (" << playerX << ", " << playerY << ")" << std::endl;
    } else {
        registry.emplace<Position>(playerEntity, 246.0f, 400.0f);
        std::cout << "[MainGameState] Jugador en posición por defecto" << std::endl;
    }
    
    registry.emplace<Velocity>(playerEntity, 0.0f, 0.0f);
    registry.emplace<Size>(playerEntity, 20.0f, 50.0f);
    registry.emplace<Gravity>(playerEntity, 1100.0f);
    registry.emplace<OnGround>(playerEntity, true);
    registry.emplace<Jumping>(playerEntity, false);
    registry.emplace<HorizontalSpeed>(playerEntity, 200.0f);
    registry.emplace<JumpForce>(playerEntity, -500.0f);
    registry.emplace<RenderRect>(playerEntity, BLUE);

    Sprite spriteComp(m_charTexture, 6, 6);
    spriteComp.currentRow = 2;      // Fila 3 (índice 2)
    spriteComp.maxFrames = 5;       // 5 frames de animación
    spriteComp.frameTime = 0.1f;    // Velocidad (ajusta si va muy rápido/lento)
    
    registry.emplace<Sprite>(playerEntity, spriteComp);


    // Vida inicial del jugador (componente ECS)
    registry.emplace<Lives>(playerEntity, 5);
    registry.emplace<ScrollableY>(playerEntity, 50.0f);
    
    // ===== MARCAR BLOQUES INICIALES COMO PROCESADOS =====
    enemySpawnSystem.init(registry);
    
    showWelcome = false;
    gameActive = true;

    // Iniciar música de gameplay
    AudioSystem::getInstance().playGameplayMusic();
    AudioSystem::getInstance().playThunderMusic();

    std::cout << "[MainGameState] Gameplay iniciado correctamente" << std::endl;
}

void MainGameState::handleInput() {
    // Toggle debug info
    if (IsKeyPressed(KEY_F1)) {
        showDebugInfo = !showDebugInfo;
    }
    
    // Toggle pausa con Enter o Start del gamepad
    if (IsKeyPressed(KEY_ENTER) || 
        (IsGamepadAvailable(0) && IsGamepadButtonPressed(0, GAMEPAD_BUTTON_MIDDLE_RIGHT))) {
        isPaused = !isPaused;
        
        if (isPaused) {
            AudioSystem::getInstance().pauseGameplayMusic();
            AudioSystem::getInstance().pauseThunderMusic();
        } else {
            AudioSystem::getInstance().resumeGameplayMusic();
            AudioSystem::getInstance().resumeThunderMusic();
        }
    }
}

void MainGameState::update(float deltaTime) {
    
    // Actualizar música de gameplay
    // Si está pausado, solo actualizar música (para que no se corte el buffer)
    AudioSystem::getInstance().updateGameplayMusic();
    AudioSystem::getInstance().updateThunderMusic();
    
    // Si está pausado, no actualizar lógica del juego
    if (isPaused) {
        return;
    }
    
    if (!gameActive) return;

    
    // ===== ACTUALIZAR TIMER =====
    if (!registry.valid(gameManagerEntity)) return;
    
    auto& timer = registry.get<GameTimer>(gameManagerEntity);
    timer.remaining -= deltaTime;
    
    // ===== ACTUALIZAR VELOCIDAD DEL JUEGO =====
    auto& gameSpeed = registry.get<GameSpeed>(gameManagerEntity);
    gameSpeed.elapsedTime += deltaTime;
    
    // Incrementar multiplicador gradualmente: empieza en 1.0, aumenta 0.05 por segundo
    // Esto significa que después de 20 segundos, la velocidad será 2x
    // Después de 40 segundos, será 3x (máximo)
    gameSpeed.multiplier = gameSpeed.baseMultiplier + (gameSpeed.increaseRate * gameSpeed.elapsedTime);
    
    // Limitar al máximo configurado
    if (gameSpeed.multiplier > gameSpeed.maxMultiplier) {
        gameSpeed.multiplier = gameSpeed.maxMultiplier;
    }
    
    // Verificar game over por tiempo
    if (timer.remaining <= 0) {
        auto& score = registry.get<Score>(gameManagerEntity);
        int elapsedTime = (int)(30.0f - timer.remaining);

        // Detener música de gameplay
        AudioSystem::getInstance().stopGameplayMusic(); 
        AudioSystem::getInstance().stopThunderMusic();

        this->state_machine->add_state(
            std::make_unique<GameOverState>(score.value, elapsedTime),
            true
        );
        return;
    }
    
    // ===== ACTUALIZAR SISTEMAS =====
    inputSystem.update(registry, deltaTime);
    physicsSystem.update(registry, deltaTime);
    collisionSystem.update(registry);
    scrollSystem.update(registry, deltaTime);
    blockSpawnSystem.update(registry, configEntity);
    powerUpSystem.updateShields(registry, deltaTime);
    
    // Generar enemigos
    if (initialBlockEntity != entt::null && registry.valid(initialBlockEntity)) {
        enemySpawnSystem.updateWithExclusion(registry, configEntity, initialBlockEntity);
    } else {
        enemySpawnSystem.update(registry, configEntity);
    }
    
    enemyMovementSystem.update(registry, deltaTime);
    // Detectar recogida de power-ups y aplicar efectos
    powerUpSystem.update(registry);
    
    // ===== VERIFICAR COLISIÓN CON ENEMIGOS =====
    playerEnemyCollisionSystem.update(registry, deltaTime);
    
    // ===== VERIFICAR COLISIÓN CON SPIKES =====
    spikeCollisionSystem.update(registry, deltaTime);
    
    cleanupSystem.update(registry, GetScreenHeight());

    // ===== VERIFICAR GAME OVER POR VIDAS =====
    if (registry.valid(playerEntity) && registry.all_of<Lives>(playerEntity)) {
        auto& lives = registry.get<Lives>(playerEntity);  // ¡FALTABA ESTA LÍNEA!
        if (lives.value <= 0) {
            auto& score = registry.get<Score>(gameManagerEntity);
            int elapsedTime = (int)(30.0f - timer.remaining);

            // Detener música de gameplay
            AudioSystem::getInstance().stopGameplayMusic(); 
            AudioSystem::getInstance().stopThunderMusic();

            this->state_machine->add_state(
                std::make_unique<GameOverState>(score.value, elapsedTime),
                true
            );
            gameActive = false;
            return;
        }
    }
    
    // ===== VERIFICAR GAME OVER POR CAÍDA =====
    checkGameOver();
    
    // ===== ACTUALIZAR PUNTUACIÓN =====
    updateScore(deltaTime);
}

void MainGameState::checkGameOver() {
    if (!registry.valid(playerEntity)) return;
    
    auto& playerPos = registry.get<Position>(playerEntity);
    auto& playerSize = registry.get<Size>(playerEntity);
    
    const float graciaZone = 80.0f;
    const float deathLine = GetScreenHeight() + graciaZone;
    
    float playerBottom = playerPos.y + playerSize.height;
    
    if (playerBottom > deathLine) {
        auto& score = registry.get<Score>(gameManagerEntity);
        int elapsedTime = 0;
        if (registry.valid(gameManagerEntity) && registry.all_of<GameTimer>(gameManagerEntity)) {
            auto& timer = registry.get<GameTimer>(gameManagerEntity);
            elapsedTime = (int)(30.0f - timer.remaining);
        }


        // Detener música de gameplay
        AudioSystem::getInstance().stopGameplayMusic(); 
        AudioSystem::getInstance().stopThunderMusic();

        this->state_machine->add_state(
            std::make_unique<GameOverState>(score.value, elapsedTime),
            true
        );
        gameActive = false;
    }
}

void MainGameState::updateScore(float deltaTime) {
    // Delegar la lógica de puntuación al ScoreSystem (usa deltaTime para acumulador)
    scoreSystem.update(registry, deltaTime);
}

void MainGameState::render() {
    BeginDrawing();
    ClearBackground(SKYBLUE);
    
    renderSystem.render(registry, isPaused);
    uiRenderSystem.render(registry);
    
    if (showDebugInfo) {
        debugSystem.render(registry);
    }
    
    // UI inferior
    int bottomY = GetScreenHeight() - 30;
    if (!showDebugInfo) {
        DrawText(_("F1: Debug Info"), 10, bottomY, 14, ColorAlpha(WHITE, 0.7f));
    } else {
        DrawText(_("F1: Ocultar Debug"), 10, bottomY, 14, ColorAlpha(YELLOW, 0.9f));
    }
    
    if (IsGamepadAvailable(0)) {
        DrawText(_("Mando Conectado"), 10, bottomY - 20, 14, DARKGREEN);
    }


    // Mostrar overlay de pausa
    if (isPaused) {
        // Overlay oscuro
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), ColorAlpha(BLACK, 0.5f));
        
        // Texto de pausa
        const char* pauseText = _("PAUSA");
        int fontSize = 40;
        int textWidth = MeasureText(pauseText, fontSize);
        DrawText(pauseText, (GetScreenWidth() - textWidth) / 2, GetScreenHeight() / 2 - 20, fontSize, WHITE);
        
        const char* resumeText = _("Presiona ENTER o START para continuar");
        int smallSize = 16;
        int smallWidth = MeasureText(resumeText, smallSize);
        DrawText(resumeText, (GetScreenWidth() - smallWidth) / 2, GetScreenHeight() / 2 + 30, smallSize, LIGHTGRAY);
    }

    EndDrawing();
}
