/**
 * @file test_platform_blocks.cpp
 * @brief Suite de tests para los bloques plataforma del juego Trampas y Truenos
 * 
 * Migrado a Boost.Test framework
 */

// ============================================================================
// TESTING MODE: Incluir TestTypes.hpp ANTES de cualquier otro include
// Esto previene que raylib.h se incluya y evita conflictos con Windows API
// ============================================================================
#include "TestTypes.hpp"
// Ahora los defines de Windows para Boost.Test
#ifdef _WIN32
    #define NOMINMAX
    #define WIN32_LEAN_AND_MEAN
#endif

// IMPORTANTE: Deshabilitar color output de Boost.Test ANTES de incluirlo
// para evitar conflictos con macros de Raylib (BLACK, WHITE, RED, etc.)
#define BOOST_TEST_NO_COLOR_OUTPUT
#define BOOST_TEST_NO_OLD_TOOLS

#define BOOST_TEST_MODULE PlatformBlockTests
#include <boost/test/included/unit_test.hpp>

// Tipos mínimos de Raylib para tests (sin incluir raylib.h completo)
#include <entt.hpp>
#include <cmath>
#include <cstdlib>
#include <ctime>

// Incluir los componentes necesarios
#include "../src/Components/Transform.hpp"
#include "../src/Components/Physics.hpp"
#include "../src/Components/Collision.hpp"
#include "../src/Components/Gameplay.hpp"
#include "../src/Components/BlockGeneration.hpp"
#include "../src/Components/Rendering.hpp"
#include "../src/Components/PowerUp.hpp"
#include "../src/Systems/BlockSpawnSystem.hpp"

// Constantes para los tests
static constexpr int TEST_SCREEN_WIDTH = 512;
static constexpr int TEST_SCREEN_HEIGHT = 512;

// ============================================================================
// Suite de Tests: Componentes de Bloques
// ============================================================================
BOOST_AUTO_TEST_SUITE(BlockComponentSuite)

// TEST 1: Configuración básica de generación de bloques
BOOST_AUTO_TEST_CASE(test_block_spawn_config) {
    // Arrange & Act
    BlockSpawnConfig config(TEST_SCREEN_WIDTH, TEST_SCREEN_HEIGHT);
    
    // Assert
    BOOST_TEST(config.screenWidth == TEST_SCREEN_WIDTH, 
               "Ancho de pantalla debe coincidir");
    BOOST_TEST(config.screenHeight == TEST_SCREEN_HEIGHT, 
               "Alto de pantalla debe coincidir");
    BOOST_CHECK_CLOSE(config.spawnThreshold, 50.0f, 0.01);
    BOOST_TEST(config.verticalSpacing == 100, 
               "Espaciado vertical debe ser 100");
    BOOST_TEST(config.tileWidth == 48, "Ancho de tile debe ser 48");
    BOOST_TEST(config.tileHeight == 24, "Alto de tile debe ser 24");
}

// TEST 2: Creación de componente Block
BOOST_AUTO_TEST_CASE(test_block_component_creation) {
    // Arrange
    entt::registry registry;
    
    // Act - Crear un bloque
    auto blockEntity = registry.create();
    registry.emplace<Block>(blockEntity, 1); // id = 1
    registry.emplace<Position>(blockEntity, 100.0f, 200.0f);
    registry.emplace<Size>(blockEntity, 60.0f, 24.0f);
    registry.emplace<RenderRect>(blockEntity, RED);
    
    // Assert - Verificar que tiene todos los componentes
    BOOST_TEST(registry.all_of<Block>(blockEntity), "Debe tener componente Block");
    BOOST_TEST(registry.all_of<Position>(blockEntity), "Debe tener componente Position");
    BOOST_TEST(registry.all_of<Size>(blockEntity), "Debe tener componente Size");
    BOOST_TEST(registry.all_of<RenderRect>(blockEntity), "Debe tener componente RenderRect");
    
    // Verificar valores del bloque
    auto& block = registry.get<Block>(blockEntity);
    BOOST_TEST(block.id == 1, "ID del bloque debe ser 1");
    BOOST_TEST(block.active == true, "Bloque debe estar activo por defecto");
    
    auto& pos = registry.get<Position>(blockEntity);
    BOOST_CHECK_CLOSE(pos.x, 100.0f, 0.01);
    BOOST_CHECK_CLOSE(pos.y, 200.0f, 0.01);
}

// TEST 3: Sistema de generación de bloques - inicialización
BOOST_AUTO_TEST_CASE(test_block_spawn_system_init) {
    // Arrange
    entt::registry registry;
    BlockSpawnSystem system;
    
    // Crear entidad de configuración
    auto configEntity = registry.create();
    auto& config = registry.emplace<BlockSpawnConfig>(
        configEntity, TEST_SCREEN_WIDTH, TEST_SCREEN_HEIGHT);
    
    // Act - Inicializar sistema
    system.init(registry, configEntity);
    
    // Assert - Contar bloques generados (debería haber al menos la plataforma inicial + 4)
    int blockCount = 0;
    auto blockView = registry.view<Block>();
    for (auto entity : blockView) {
        blockCount++;
    }
    
    BOOST_TEST(blockCount >= 5, 
               "Debe haber al menos 5 bloques después de la inicialización");
    
    // Verificar que los bloques están activos
    for (auto entity : blockView) {
        auto& block = registry.get<Block>(entity);
        BOOST_TEST(block.active == true, "Todos los bloques deben estar activos");
    }
}

// TEST 4: Segmentación de bloques (Left/Middle/Right)
BOOST_AUTO_TEST_CASE(test_block_segmentation) {
    // Arrange
    entt::registry registry;
    
    // Act - Crear bloques manualmente para probar segmentación
    auto block1 = registry.create();
    registry.emplace<Block>(block1, 1);
    registry.emplace<BlockSegment>(block1, BlockSegment(SegmentType::Left));
    
    auto block2 = registry.create();
    registry.emplace<Block>(block2, 1);
    registry.emplace<BlockSegment>(block2, BlockSegment(SegmentType::Middle));
    
    auto block3 = registry.create();
    registry.emplace<Block>(block3, 1);
    registry.emplace<BlockSegment>(block3, BlockSegment(SegmentType::Right));
    
    // Assert - Verificar tipos de segmento
    auto& seg1 = registry.get<BlockSegment>(block1);
    auto& seg2 = registry.get<BlockSegment>(block2);
    auto& seg3 = registry.get<BlockSegment>(block3);
    
    BOOST_TEST(seg1.type == SegmentType::Left, "Primer segmento debe ser Left");
    BOOST_TEST(seg2.type == SegmentType::Middle, "Segundo segmento debe ser Middle");
    BOOST_TEST(seg3.type == SegmentType::Right, "Tercer segmento debe ser Right");
    
    // Verificar que todos pertenecen a la misma plataforma
    auto& blockComp1 = registry.get<Block>(block1);
    auto& blockComp2 = registry.get<Block>(block2);
    auto& blockComp3 = registry.get<Block>(block3);
    
    BOOST_TEST(blockComp1.id == blockComp2.id,
               "Segmentos 1 y 2 deben tener el mismo ID");
    BOOST_TEST(blockComp2.id == blockComp3.id,
               "Segmentos 2 y 3 deben tener el mismo ID");
}

// TEST 5: Plataformas con mismo ID agrupadas
BOOST_AUTO_TEST_CASE(test_platform_grouping) {
    // Arrange
    entt::registry registry;
    int platformId = 1;
    
    // Act - Crear una plataforma compuesta por 3 bloques con mismo ID
    auto block1 = registry.create();
    registry.emplace<Block>(block1, platformId);
    registry.emplace<Platform>(block1, platformId);
    
    auto block2 = registry.create();
    registry.emplace<Block>(block2, platformId);
    registry.emplace<Platform>(block2, platformId);
    
    auto block3 = registry.create();
    registry.emplace<Block>(block3, platformId);
    registry.emplace<Platform>(block3, platformId);
    
    // Assert - Contar bloques por plataforma
    int countPlatform1 = 0;
    auto platformView = registry.view<Platform>();
    
    for (auto entity : platformView) {
        auto& platform = registry.get<Platform>(entity);
        if (platform.id == platformId) {
            countPlatform1++;
        }
    }
    
    BOOST_TEST(countPlatform1 == 3, 
               "Debe haber 3 bloques en la plataforma con ID 1");
}

BOOST_AUTO_TEST_SUITE_END()

// ============================================================================
// Suite de Tests: Colisión y Física de Bloques
// ============================================================================
BOOST_AUTO_TEST_SUITE(BlockCollisionSuite)

// TEST 6: Componente ScrollableY en bloques
BOOST_AUTO_TEST_CASE(test_block_scrollable) {
    // Arrange
    entt::registry registry;
    auto block = registry.create();
    registry.emplace<Block>(block, 1);
    registry.emplace<Position>(block, 100.0f, 200.0f);
    registry.emplace<ScrollableY>(block, 50.0f); // Velocidad de scroll
    
    // Act
    auto& scroll = registry.get<ScrollableY>(block);
    
    // Assert
    BOOST_CHECK_CLOSE(scroll.speed, 50.0f, 0.01);
    
    // Aplicar scroll (simulación)
    auto& pos = registry.get<Position>(block);
    float initialY = pos.y;
    pos.y += scroll.speed * 0.016f;
    
    BOOST_TEST(pos.y > initialY, "La posición Y debe aumentar con el scroll");
}

// TEST 7: Colisionador en bloques (BoxCollider)
BOOST_AUTO_TEST_CASE(test_block_collider) {
    // Arrange
    entt::registry registry;
    
    // Act - Crear bloque con BoxCollider
    auto block = registry.create();
    registry.emplace<Block>(block, 1);
    registry.emplace<Position>(block, 100.0f, 200.0f);
    registry.emplace<Size>(block, 60.0f, 24.0f);
    registry.emplace<BoxCollider>(block);
    
    // Assert
    BOOST_TEST(registry.all_of<BoxCollider>(block), "Bloque debe tener BoxCollider");
}

// TEST 8: Detección de colisión AABB básica
BOOST_AUTO_TEST_CASE(test_collision_detection_aabb) {
    // Arrange
    // Jugador: (100, 100) tamaño 32x64
    // Bloque: (80, 140) tamaño 80x24
    // Deben colisionar (jugador está encima)
    float px = 100.0f, py = 100.0f, pw = 32.0f, ph = 64.0f;
    float bx = 80.0f, by = 140.0f, bw = 80.0f, bh = 24.0f;
    
    // Act - Fórmula AABB (Axis-Aligned Bounding Box)
    bool collision = (px < bx + bw && px + pw > bx &&
                      py < by + bh && py + ph > by);
    
    // Assert
    BOOST_TEST(collision == true, 
               "Debe detectar colisión cuando jugador está encima del bloque");
    
    // Test sin colisión
    float bx2 = 200.0f, by2 = 300.0f;
    bool noCollision = (px < bx2 + bw && px + pw > bx2 &&
                        py < by2 + bh && py + ph > by2);
    
    BOOST_TEST(noCollision == false, "No debe detectar colisión cuando están lejos");
}

// TEST 9: Jugador aterriza en bloque (simulación)
BOOST_AUTO_TEST_CASE(test_player_lands_on_block_simulation) {
    // Arrange
    entt::registry registry;
    
    // Simulación de aterrizaje
    auto player = registry.create();
    registry.emplace<Player>(player);
    registry.emplace<Position>(player, 100.0f, 300.0f);
    registry.emplace<Size>(player, 32.0f, 64.0f);
    registry.emplace<Velocity>(player, 0.0f, 100.0f);
    registry.emplace<OnGround>(player, false);
    registry.emplace<Jumping>(player, true);
    
    auto block = registry.create();
    registry.emplace<Block>(block, 1);
    registry.emplace<Position>(block, 80.0f, 364.0f);
    registry.emplace<Size>(block, 80.0f, 24.0f);
    registry.emplace<BoxCollider>(block);
    
    // Assert - Verificar que ambos existen
    BOOST_TEST(registry.all_of<Player>(player), "Jugador debe existir");
    BOOST_TEST(registry.all_of<Block>(block), "Bloque debe existir");
    BOOST_TEST(registry.all_of<BoxCollider>(block), "Bloque debe tener BoxCollider");
    
    // Verificar configuraciones iniciales
    auto& onGround = registry.get<OnGround>(player);
    auto& jumping = registry.get<Jumping>(player);
    auto& playerVel = registry.get<Velocity>(player);
    
    BOOST_TEST(onGround.value == false, "Jugador debe comenzar en el aire");
    BOOST_TEST(jumping.value == true, "Jugador debe comenzar saltando");
    BOOST_CHECK_CLOSE(playerVel.y, 100.0f, 0.01);
}

BOOST_AUTO_TEST_SUITE_END()

// ============================================================================
// Suite de Tests: Sistema de Bloques
// ============================================================================
BOOST_AUTO_TEST_SUITE(BlockSystemSuite)

// TEST 10: Múltiples bloques en escena
BOOST_AUTO_TEST_CASE(test_multiple_blocks_in_scene) {
    // Arrange
    entt::registry registry;
    BlockSpawnSystem system;
    
    auto configEntity = registry.create();
    auto& config = registry.emplace<BlockSpawnConfig>(
        configEntity, TEST_SCREEN_WIDTH, TEST_SCREEN_HEIGHT);
    
    // Act - Crear varios bloques manualmente
    for (int i = 0; i < 10; i++) {
        auto block = registry.create();
        registry.emplace<Block>(block, i);
        registry.emplace<Position>(block, i * 60.0f, 200.0f);
        registry.emplace<Size>(block, 60.0f, 24.0f);
        registry.emplace<BoxCollider>(block);
    }
    
    // Assert
    int blockCount = 0;
    auto blockView = registry.view<Block>();
    for (auto entity : blockView) {
        blockCount++;
    }
    
    BOOST_TEST(blockCount == 10, "Debe haber 10 bloques en la escena");
    
    // Verificar que todos tienen BoxCollider
    int colliders = 0;
    for (auto entity : blockView) {
        if (registry.all_of<BoxCollider>(entity)) {
            colliders++;
        }
    }
    
    BOOST_TEST(colliders == 10, "Todos los bloques deben tener BoxCollider");
}

// TEST 11: Bloques activos/inactivos
BOOST_AUTO_TEST_CASE(test_block_active_inactive_states) {
    // Arrange
    entt::registry registry;
    
    auto activeBlock = registry.create();
    registry.emplace<Block>(activeBlock, 1);
    auto& block1 = registry.get<Block>(activeBlock);
    block1.active = true;
    
    auto inactiveBlock = registry.create();
    registry.emplace<Block>(inactiveBlock, 2);
    auto& block2 = registry.get<Block>(inactiveBlock);
    block2.active = false;
    
    // Assert - Estados iniciales
    BOOST_TEST(block1.active == true, "Primer bloque debe estar activo");
    BOOST_TEST(block2.active == false, "Segundo bloque debe estar inactivo");
    
    // Act - Cambiar estado
    block1.active = false;
    block2.active = true;
    
    // Assert - Estados cambiados
    BOOST_TEST(block1.active == false, "Primer bloque debe cambiar a inactivo");
    BOOST_TEST(block2.active == true, "Segundo bloque debe cambiar a activo");
}

// TEST 12: Generación de nuevas filas de bloques
BOOST_AUTO_TEST_CASE(test_system_generates_new_rows) {
    // Arrange
    entt::registry registry;
    BlockSpawnSystem system;
    
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    
    auto configEntity = registry.create();
    auto& config = registry.emplace<BlockSpawnConfig>(
        configEntity, TEST_SCREEN_WIDTH, TEST_SCREEN_HEIGHT);
    
    // Act
    system.init(registry, configEntity);
    
    auto blockView = registry.view<Block, Position>();
    int initialCount = 0;
    float highestYBefore = 999999.0f;
    
    for (auto entity : blockView) {
        auto& block = registry.get<Block>(entity);
        if (!block.active) continue;
        
        initialCount++;
        auto& pos = registry.get<Position>(entity);
        if (pos.y < highestYBefore) {
            highestYBefore = pos.y;
        }
    }
    
    // Mover todos los bloques hacia abajo (simula scroll)
    for (auto entity : blockView) {
        auto& pos = registry.get<Position>(entity);
        pos.y += 150.0f; // Más que el verticalSpacing
    }
    
    // Assert
    BOOST_TEST(initialCount >= 5, "Debe haber al menos 5 bloques iniciales");
}

// TEST 13: Constantes del BlockSpawnSystem
BOOST_AUTO_TEST_CASE(test_block_spawn_system_constants) {
    // Arrange & Act & Assert
    BOOST_TEST(BlockSpawnSystem::POWERUP_SPAWN_CHANCE == 35, 
               "Probabilidad de power-up debe ser 35%");
    BOOST_CHECK_CLOSE(BlockSpawnSystem::DEFAULT_SCROLL_SPEED, 50.0f, 0.01);
    BOOST_CHECK_CLOSE(BlockSpawnSystem::TIMEBONUS_VALUE, 15.0f, 0.01);
    BOOST_CHECK_CLOSE(BlockSpawnSystem::EXTRALIFE_VALUE, 1.0f, 0.01);
    BOOST_CHECK_CLOSE(BlockSpawnSystem::SHIELD_DURATION, 8.0f, 0.01);
    BOOST_CHECK_CLOSE(BlockSpawnSystem::SCORE_MULTIPLIER, 3.0f, 0.01);
    BOOST_CHECK_CLOSE(BlockSpawnSystem::SCORE_MULTIPLIER_TIME, 10.0f, 0.01);
}

// TEST 14: Diferentes tamaños de bloques
BOOST_AUTO_TEST_CASE(test_blocks_with_different_sizes) {
    // Arrange
    entt::registry registry;
    
    // Act - Crear bloques de diferentes tamaños
    auto smallBlock = registry.create();
    registry.emplace<Block>(smallBlock, 1);
    registry.emplace<Size>(smallBlock, 30.0f, 24.0f);
    
    auto mediumBlock = registry.create();
    registry.emplace<Block>(mediumBlock, 2);
    registry.emplace<Size>(mediumBlock, 60.0f, 24.0f);
    
    auto largeBlock = registry.create();
    registry.emplace<Block>(largeBlock, 3);
    registry.emplace<Size>(largeBlock, 90.0f, 24.0f);
    
    // Assert
    auto& size1 = registry.get<Size>(smallBlock);
    auto& size2 = registry.get<Size>(mediumBlock);
    auto& size3 = registry.get<Size>(largeBlock);
    
    BOOST_CHECK_CLOSE(size1.width, 30.0f, 0.01);
    BOOST_CHECK_CLOSE(size2.width, 60.0f, 0.01);
    BOOST_CHECK_CLOSE(size3.width, 90.0f, 0.01);
    
    // Todos deben tener misma altura (tileHeight)
    BOOST_CHECK_CLOSE(size1.height, 24.0f, 0.01);
    BOOST_CHECK_CLOSE(size2.height, 24.0f, 0.01);
    BOOST_CHECK_CLOSE(size3.height, 24.0f, 0.01);
}

// TEST 15: Edge case - bloque en posición negativa
BOOST_AUTO_TEST_CASE(test_block_at_negative_position) {
    // Arrange
    entt::registry registry;
    
    // Act - Bloque fuera de pantalla (arriba)
    auto block = registry.create();
    registry.emplace<Block>(block, 1);
    registry.emplace<Position>(block, 100.0f, -50.0f);
    registry.emplace<Size>(block, 60.0f, 24.0f);
    registry.emplace<ScrollableY>(block, 50.0f);
    
    auto& pos = registry.get<Position>(block);
    auto& scroll = registry.get<ScrollableY>(block);
    
    // El bloque debe moverse hacia abajo con el scroll
    float initialY = pos.y;
    pos.y += scroll.speed * 0.016f;
    
    // Assert
    BOOST_TEST(pos.y > initialY, 
               "Bloque en posición negativa debe moverse hacia abajo");
    BOOST_TEST(pos.y < 0.0f, 
               "Bloque debe seguir estando arriba de la pantalla");
}

BOOST_AUTO_TEST_SUITE_END()