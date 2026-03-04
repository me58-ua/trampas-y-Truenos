/**
 * @file test_character.cpp
 * @brief Suite de tests para el sistema del Personaje (Player) del juego Trampas y Truenos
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

#define BOOST_TEST_MODULE CharacterTests
#include <boost/test/included/unit_test.hpp>

#include <entt.hpp>
#include <cmath>

// Incluir los componentes necesarios
#include "../src/Components/Transform.hpp"
#include "../src/Components/Physics.hpp"
#include "../src/Components/Gameplay.hpp"
#include "../src/Components/Rendering.hpp"

// ============================================================================
// Suite de Tests del Personaje (Player)
// ============================================================================
BOOST_AUTO_TEST_SUITE(CharacterTestSuite)

// ============================================================================
// TEST 1: Jugador se puede crear con todos los componentes necesarios
// ============================================================================
BOOST_AUTO_TEST_CASE(test_player_with_all_components) {
    // Arrange
    entt::registry registry;
    auto player = registry.create();
    
    // Act - Añadir todos los componentes del jugador
    registry.emplace<Player>(player);
    registry.emplace<Position>(player, 100.0f, 200.0f);
    registry.emplace<Velocity>(player, 0.0f, 0.0f);
    registry.emplace<Size>(player, 32.0f, 64.0f);
    registry.emplace<Gravity>(player, 1100.0f);
    registry.emplace<OnGround>(player, true);
    registry.emplace<JumpForce>(player, -450.0f);
    registry.emplace<HorizontalSpeed>(player, 200.0f);
    registry.emplace<Lives>(player, 3);
    registry.emplace<Jumping>(player, false);
    
    // Assert - Verificar que todos los componentes existen
    BOOST_TEST(registry.all_of<Player>(player), "Debe tener componente Player");
    BOOST_TEST(registry.all_of<Position>(player), "Debe tener componente Position");
    BOOST_TEST(registry.all_of<Velocity>(player), "Debe tener componente Velocity");
    BOOST_TEST(registry.all_of<Size>(player), "Debe tener componente Size");
    BOOST_TEST(registry.all_of<Gravity>(player), "Debe tener componente Gravity");
    BOOST_TEST(registry.all_of<OnGround>(player), "Debe tener componente OnGround");
    BOOST_TEST(registry.all_of<JumpForce>(player), "Debe tener componente JumpForce");
    BOOST_TEST(registry.all_of<HorizontalSpeed>(player), "Debe tener componente HorizontalSpeed");
    BOOST_TEST(registry.all_of<Lives>(player), "Debe tener componente Lives");
    BOOST_TEST(registry.all_of<Jumping>(player), "Debe tener componente Jumping");
    
    // Verificar valores
    auto& pos = registry.get<Position>(player);
    BOOST_CHECK_CLOSE(pos.x, 100.0f, 0.01);
    BOOST_CHECK_CLOSE(pos.y, 200.0f, 0.01);
    
    auto& lives = registry.get<Lives>(player);
    BOOST_TEST(lives.value == 3, "Lives debe ser 3");
}

// ============================================================================
// TEST 2: La gravedad se aplica cuando el jugador NO está en el suelo
// ============================================================================
BOOST_AUTO_TEST_CASE(test_gravity_applies_when_not_on_ground) {
    // Arrange
    entt::registry registry;
    auto player = registry.create();
    registry.emplace<Player>(player);
    registry.emplace<Velocity>(player, 0.0f, 0.0f);
    registry.emplace<Gravity>(player, 1100.0f);
    registry.emplace<OnGround>(player, false); // NO está en el suelo
    
    float deltaTime = 0.016f; // ~60 FPS
    
    // Act - Simular la lógica del PhysicsSystem (aplicar gravedad)
    auto& vel = registry.get<Velocity>(player);
    auto& gravity = registry.get<Gravity>(player);
    auto& onGround = registry.get<OnGround>(player);
    
    if (!onGround.value) {
        vel.y += gravity.value * deltaTime;
    }
    
    // Assert
    float expectedVelY = 1100.0f * 0.016f; // 17.6
    BOOST_CHECK_CLOSE(vel.y, expectedVelY, 0.1);
}

// ============================================================================
// TEST 3: El salto se aplica cuando el jugador está en el suelo
// ============================================================================
BOOST_AUTO_TEST_CASE(test_jump_applies_when_on_ground) {
    // Arrange
    entt::registry registry;
    auto player = registry.create();
    registry.emplace<Player>(player);
    registry.emplace<Velocity>(player, 0.0f, 0.0f);
    registry.emplace<JumpForce>(player, -450.0f);
    registry.emplace<OnGround>(player, true); // Está en el suelo
    registry.emplace<Jumping>(player, false);
    
    // Act - Simular que se presiona salto mientras está en el suelo
    auto& vel = registry.get<Velocity>(player);
    auto& jumpForce = registry.get<JumpForce>(player);
    auto& onGround = registry.get<OnGround>(player);
    auto& jumping = registry.get<Jumping>(player);
    
    if (onGround.value) {
        vel.y = jumpForce.value;
        onGround.value = false;
        jumping.value = true;
    }
    
    // Assert
    BOOST_CHECK_CLOSE(vel.y, -450.0f, 0.01);
    BOOST_TEST(onGround.value == false, "OnGround debe ser false después de saltar");
    BOOST_TEST(jumping.value == true, "Jumping debe ser true después de saltar");
}

// ============================================================================
// TEST 4: No se puede saltar cuando NO está en el suelo (prevenir doble salto)
// ============================================================================
BOOST_AUTO_TEST_CASE(test_cannot_jump_when_not_on_ground) {
    // Arrange
    entt::registry registry;
    auto player = registry.create();
    registry.emplace<Player>(player);
    registry.emplace<Velocity>(player, 0.0f, 100.0f); // Ya cayendo
    registry.emplace<JumpForce>(player, -450.0f);
    registry.emplace<OnGround>(player, false); // NO está en el suelo
    
    auto& vel = registry.get<Velocity>(player);
    auto& jumpForce = registry.get<JumpForce>(player);
    auto& onGround = registry.get<OnGround>(player);
    
    float originalVelY = vel.y;
    
    // Act - Simular intento de salto en el aire
    if (onGround.value) { // Esta condición debe ser falsa
        vel.y = jumpForce.value;
        onGround.value = false;
    }
    
    // Assert - La velocidad Y no debe cambiar porque no estaba en el suelo
    BOOST_CHECK_CLOSE(vel.y, originalVelY, 0.01);
}

// Tests de colisión con enemigos movidos a test_traps.cpp

// ============================================================================
// ============================================================================
// TEST 5: Se aplica invulnerabilidad después de recibir daño
// ============================================================================
// ============================================================================
BOOST_AUTO_TEST_CASE(test_invulnerability_applied_after_damage) {
    // Arrange
    entt::registry registry;
    auto player = registry.create();
    registry.emplace<Player>(player);
    registry.emplace<Lives>(player, 3);
    
    BOOST_TEST(!registry.all_of<Invulnerable>(player), 
               "El jugador no debe tener invulnerabilidad inicialmente");
    
    // Act - Simular recibir daño
    auto& lives = registry.get<Lives>(player);
    lives.value -= 1;
    registry.emplace<Invulnerable>(player, 2.0f);
    
    // Assert
    BOOST_TEST(registry.all_of<Invulnerable>(player), 
               "El jugador debe tener invulnerabilidad después del daño");
    
    auto& invuln = registry.get<Invulnerable>(player);
    BOOST_CHECK_CLOSE(invuln.remaining, 2.0f, 0.01);
}

// ============================================================================
// ============================================================================
// TEST 6: El jugador no puede moverse fuera del borde izquierdo
// ============================================================================ de la pantalla
// ============================================================================
BOOST_AUTO_TEST_CASE(test_player_cannot_move_left_of_screen) {
    // Arrange
    entt::registry registry;
    auto player = registry.create();
    registry.emplace<Player>(player);
    registry.emplace<Position>(player, -50.0f, 100.0f); // Posición fuera de la pantalla
    registry.emplace<Size>(player, 32.0f, 64.0f);
    
    // Act - Simular la lógica del PhysicsSystem para limitar posición
    auto& pos = registry.get<Position>(player);
    if (pos.x < 0) {
        pos.x = 0;
    }
    
    // Assert
    BOOST_CHECK_CLOSE(pos.x, 0.0f, 0.01);
}

BOOST_AUTO_TEST_SUITE_END()