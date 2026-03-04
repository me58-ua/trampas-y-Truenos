/**
 * @file test_traps.cpp
 * @brief Suite de tests para el sistema de Trampas (Spikes y Enemigos) del juego Trampas y Truenos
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

#define BOOST_TEST_MODULE TrapsTests
#include <boost/test/included/unit_test.hpp>

#include <entt.hpp>
#include "../src/Components/Transform.hpp"
#include "../src/Components/Physics.hpp"
#include "../src/Components/Collision.hpp"
#include "../src/Components/Gameplay.hpp"
#include "../src/Components/Rendering.hpp"

// ============================================================================
// Suite de Tests de Spikes
// ============================================================================
BOOST_AUTO_TEST_SUITE(SpikeTestSuite)

/**
 * Test 1: Verificar creación de entidad spike con componentes correctos
 */
BOOST_AUTO_TEST_CASE(test_spike_entity_creation) {
    // Arrange
    entt::registry registry;
    
    // Act
    auto spikeEntity = registry.create();
    registry.emplace<Position>(spikeEntity, 100.0f, 200.0f);
    registry.emplace<Size>(spikeEntity, 30.0f, 20.0f);
    registry.emplace<Spike>(spikeEntity, true); // spike-top
    registry.emplace<BoxCollider>(spikeEntity);
    registry.emplace<ScrollableY>(spikeEntity, 50.0f);
    
    // Assert - Verificar que los componentes existen
    BOOST_TEST(registry.all_of<Position>(spikeEntity), "Spike debe tener Position");
    BOOST_TEST(registry.all_of<Size>(spikeEntity), "Spike debe tener Size");
    BOOST_TEST(registry.all_of<Spike>(spikeEntity), "Spike debe tener componente Spike");
    BOOST_TEST(registry.all_of<BoxCollider>(spikeEntity), "Spike debe tener BoxCollider");
    BOOST_TEST(registry.all_of<ScrollableY>(spikeEntity), "Spike debe tener ScrollableY");
    
    // Verificar valores
    auto& spike = registry.get<Spike>(spikeEntity);
    BOOST_TEST(spike.isTop == true, "Spike debería ser tipo top");
    
    auto& pos = registry.get<Position>(spikeEntity);
    BOOST_CHECK_CLOSE(pos.x, 100.0f, 0.01);
    BOOST_CHECK_CLOSE(pos.y, 200.0f, 0.01);
}

/**
 * Test 2: Verificar constantes de configuración
 */
BOOST_AUTO_TEST_CASE(test_spike_constants) {
    // Arrange & Act & Assert
    BOOST_TEST(SPIKE_SPAWN_CHANCE == 50, "SPIKE_SPAWN_CHANCE debe ser 50");
    BOOST_CHECK_CLOSE(SPIKE_WIDTH_RATIO, 0.4f, 0.01);
}

/**
 * Test 3: Verificar tipos de spike (top y lower)
 */
BOOST_AUTO_TEST_CASE(test_spike_types) {
    // Arrange
    entt::registry registry;
    
    // Act
    auto spikeTop = registry.create();
    registry.emplace<Spike>(spikeTop, true);
    
    auto spikeLower = registry.create();
    registry.emplace<Spike>(spikeLower, false);
    
    // Assert
    auto& topSpike = registry.get<Spike>(spikeTop);
    auto& lowerSpike = registry.get<Spike>(spikeLower);
    
    BOOST_TEST(topSpike.isTop == true, "Primer spike debe ser tipo top");
    BOOST_TEST(lowerSpike.isTop == false, "Segundo spike debe ser tipo lower");
}

/**
 * Test 4: Verificar que spike tiene colisión (BoxCollider)
 */
BOOST_AUTO_TEST_CASE(test_spike_collision_component) {
    // Arrange
    entt::registry registry;
    
    // Act
    auto spike = registry.create();
    registry.emplace<Position>(spike, 0.0f, 0.0f);
    registry.emplace<Size>(spike, 20.0f, 15.0f);
    registry.emplace<BoxCollider>(spike);
    registry.emplace<Spike>(spike, true);
    
    // Assert
    BOOST_TEST(registry.all_of<BoxCollider>(spike), 
               "Spike debe tener BoxCollider para colisiones");
}

/**
 * Test 5: Verificar sistema de scroll del spike
 */
BOOST_AUTO_TEST_CASE(test_spike_scroll) {
    // Arrange
    entt::registry registry;
    auto spike = registry.create();
    registry.emplace<Position>(spike, 100.0f, 100.0f);
    registry.emplace<ScrollableY>(spike, 50.0f);
    
    // Act
    auto& scroll = registry.get<ScrollableY>(spike);
    
    // Assert
    BOOST_CHECK_CLOSE(scroll.speed, 50.0f, 0.01);
}

/**
 * Test 6: Verificar múltiples spikes
 */
BOOST_AUTO_TEST_CASE(test_multiple_spikes) {
    // Arrange
    entt::registry registry;
    
    // Act - Crear varios spikes
    for (int i = 0; i < 10; i++) {
        auto spike = registry.create();
        registry.emplace<Position>(spike, i * 60.0f, 200.0f);
        registry.emplace<Size>(spike, 24.0f, 16.0f);
        registry.emplace<Spike>(spike, i % 2 == 0); // Alternar entre top y lower
        registry.emplace<BoxCollider>(spike);
    }
    
    // Assert - Contar spikes
    auto view = registry.view<Spike>();
    int count = 0;
    for (auto entity : view) {
        (void)entity; // Evitar warning de variable no usada
        count++;
    }
    
    BOOST_TEST(count == 10, "Debe haber 10 spikes");
}

BOOST_AUTO_TEST_SUITE_END()

// ============================================================================
// Suite de Tests de Enemigos
// ============================================================================
BOOST_AUTO_TEST_SUITE(EnemyTestSuite)

/**
 * Test 7: Verificar creación de entidad enemigo con componentes correctos
 */
BOOST_AUTO_TEST_CASE(test_enemy_entity_creation) {
    // Arrange
    entt::registry registry;
    Rectangle platformBounds = {100.0f, 200.0f, 200.0f, 24.0f};
    
    // Act
    auto enemyEntity = registry.create();
    registry.emplace<Enemy>(enemyEntity, 24.0f, platformBounds);
    registry.emplace<Position>(enemyEntity, 150.0f, 200.0f);
    registry.emplace<RenderCircle>(enemyEntity, 16.0f, RED);
    
    // Assert
    BOOST_TEST(registry.all_of<Enemy>(enemyEntity), "Debe tener componente Enemy");
    BOOST_TEST(registry.all_of<Position>(enemyEntity), "Debe tener componente Position");
    BOOST_TEST(registry.all_of<RenderCircle>(enemyEntity), "Debe tener componente RenderCircle");
    
    auto& enemy = registry.get<Enemy>(enemyEntity);
    BOOST_CHECK_CLOSE(enemy.velocityX, 24.0f, 0.01);
    BOOST_CHECK_CLOSE(enemy.platformBounds.x, 100.0f, 0.01);
    BOOST_CHECK_CLOSE(enemy.platformBounds.width, 200.0f, 0.01);
}

/**
 * Test 8: Verificar velocidad por defecto del enemigo
 */
BOOST_AUTO_TEST_CASE(test_enemy_default_velocity) {
    // Arrange & Act
    Enemy enemy;
    
    // Assert
    BOOST_CHECK_CLOSE(enemy.velocityX, 24.0f, 0.01);
}

/**
 * Test 9: Verificar que enemigo se mueve dentro de los límites de la plataforma
 */
BOOST_AUTO_TEST_CASE(test_enemy_movement_within_bounds) {
    // Arrange
    entt::registry registry;
    Rectangle platformBounds = {100.0f, 200.0f, 200.0f, 24.0f};
    
    auto enemyEntity = registry.create();
    registry.emplace<Enemy>(enemyEntity, 24.0f, platformBounds);
    registry.emplace<Position>(enemyEntity, 150.0f, 200.0f);
    
    auto& enemy = registry.get<Enemy>(enemyEntity);
    auto& pos = registry.get<Position>(enemyEntity);
    
    float initialX = pos.x;
    float deltaTime = 0.016f; // ~60 FPS
    
    // Act - Simular movimiento
    pos.x += enemy.velocityX * deltaTime;
    
    // Assert - Debe estar moviéndose
    BOOST_TEST(pos.x > initialX, "El enemigo debe moverse hacia la derecha");
    
    // Verificar que está dentro de los límites
    BOOST_TEST(pos.x >= platformBounds.x, "Debe estar dentro del límite izquierdo");
    BOOST_TEST(pos.x <= platformBounds.x + platformBounds.width, 
               "Debe estar dentro del límite derecho");
}

/**
 * Test 10: Verificar cambio de dirección del enemigo al llegar al borde
 */
BOOST_AUTO_TEST_CASE(test_enemy_direction_change_at_edge) {
    // Arrange
    entt::registry registry;
    Rectangle platformBounds = {100.0f, 200.0f, 200.0f, 24.0f};
    float enemyRadius = 16.0f;
    
    auto enemyEntity = registry.create();
    registry.emplace<Enemy>(enemyEntity, 50.0f, platformBounds); // Velocidad más rápida
    registry.emplace<Position>(enemyEntity, 295.0f, 200.0f); // Cerca del borde derecho
    registry.emplace<RenderCircle>(enemyEntity, enemyRadius, RED);
    
    auto& enemy = registry.get<Enemy>(enemyEntity);
    auto& pos = registry.get<Position>(enemyEntity);
    auto& circle = registry.get<RenderCircle>(enemyEntity);
    
    // Act - Simular lógica de rebote en el borde
    float rightEdge = platformBounds.x + platformBounds.width;
    float leftEdge = platformBounds.x;
    
    if (pos.x + circle.radius >= rightEdge || pos.x - circle.radius <= leftEdge) {
        enemy.velocityX = -enemy.velocityX; // Cambiar dirección
    }
    
    // Assert
    BOOST_CHECK_CLOSE(enemy.velocityX, -50.0f, 0.01);
}

/**
 * Test 11: Verificar múltiples enemigos en escena
 */
BOOST_AUTO_TEST_CASE(test_multiple_enemies) {
    // Arrange
    entt::registry registry;
    Rectangle platformBounds = {100.0f, 200.0f, 400.0f, 24.0f};
    
    // Act - Crear varios enemigos
    for (int i = 0; i < 5; i++) {
        auto enemy = registry.create();
        registry.emplace<Enemy>(enemy, 24.0f + i * 4.0f, platformBounds);
        registry.emplace<Position>(enemy, 100.0f + i * 80.0f, 200.0f);
        registry.emplace<RenderCircle>(enemy, 16.0f, RED);
    }
    
    // Assert - Contar enemigos
    auto view = registry.view<Enemy>();
    int count = 0;
    for (auto entity : view) {
        (void)entity;
        count++;
    }
    
    BOOST_TEST(count == 5, "Debe haber 5 enemigos");
}

/**
 * Test 12: Verificar que enemigo procesado tiene marcador EnemyProcessed
 */
BOOST_AUTO_TEST_CASE(test_enemy_processed_marker) {
    // Arrange
    entt::registry registry;
    auto platformEntity = registry.create();
    registry.emplace<Block>(platformEntity, 1);
    
    // Act - Marcar bloque como procesado
    registry.emplace<EnemyProcessed>(platformEntity);
    
    // Assert
    BOOST_TEST(registry.all_of<EnemyProcessed>(platformEntity),
               "Bloque debe tener marcador EnemyProcessed");
}

/**
 * Test 13: Verificar que las vidas disminuyen al colisionar con un enemigo
 */
BOOST_AUTO_TEST_CASE(test_enemy_collision_damage) {
    // Arrange
    entt::registry registry;
    
    // Crear jugador
    auto player = registry.create();
    registry.emplace<Player>(player);
    registry.emplace<Lives>(player, 3);
    
    // Crear enemigo
    auto enemy = registry.create();
    registry.emplace<Enemy>(enemy);
    
    // Act - Simular colisión sin escudo
    auto& lives = registry.get<Lives>(player);
    bool hasShield = registry.all_of<Shield>(player);
    
    if (!hasShield) {
        lives.value -= 1;
        registry.emplace<Invulnerable>(player, 2.0f);
        registry.destroy(enemy);
    }
    
    // Assert
    BOOST_TEST(lives.value == 2, "Las vidas deben disminuir al colisionar");
    BOOST_TEST(!registry.valid(enemy), "El enemigo debe destruirse al impactar");
    BOOST_TEST(registry.all_of<Invulnerable>(player), "Jugador debe ser invulnerable post-daño");
}

/**
 * Test 14: Verificar que el escudo protege del daño de enemigos
 */
BOOST_AUTO_TEST_CASE(test_enemy_collision_shield) {
    // Arrange
    entt::registry registry;
    
    // Crear jugador con escudo
    auto player = registry.create();
    registry.emplace<Player>(player);
    registry.emplace<Lives>(player, 3);
    registry.emplace<Shield>(player, 5.0f);
    
    // Crear enemigo
    auto enemy = registry.create();
    registry.emplace<Enemy>(enemy);
    
    // Act - Simular colisión con escudo
    auto& lives = registry.get<Lives>(player);
    if (registry.all_of<Shield>(player)) {
        registry.destroy(enemy); // Escudo destruye enemigo
        // Vidas no bajan
    }
    
    // Assert
    BOOST_TEST(lives.value == 3, "Vidas no deben bajar con escudo activo");
    BOOST_TEST(!registry.valid(enemy), "El enemigo debe destruirse al impactar escudo");
}

BOOST_AUTO_TEST_SUITE_END()
