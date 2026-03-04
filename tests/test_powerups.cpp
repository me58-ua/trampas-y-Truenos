/**
 * @file test_powerups.cpp
 * @brief Suite de tests para el sistema de PowerUps del juego Trampas y Truenos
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

#define BOOST_TEST_MODULE PowerUpTests
#include <boost/test/included/unit_test.hpp>

#include <entt.hpp>
#include <cmath>

// Incluir los componentes necesarios
#include "../src/Components/PowerUp.hpp"
#include "../src/Components/Transform.hpp"
#include "../src/Components/Gameplay.hpp"
#include "../src/Systems/PowerUpSystem.hpp"

// ============================================================================
// Suite de Tests de PowerUps
// ============================================================================
BOOST_AUTO_TEST_SUITE(PowerUpTestSuite)

// ============================================================================
// TEST 1: Creación de PowerUp con valores por defecto
// ============================================================================
BOOST_AUTO_TEST_CASE(test_powerup_default_creation) {
    // Arrange & Act
    PowerUp pu;
    
    // Assert
    BOOST_TEST(pu.type == PowerUpType::TimeBonus, "El tipo por defecto debe ser TimeBonus");
    BOOST_CHECK_CLOSE(pu.value, 10.0f, 0.01);
    BOOST_CHECK_CLOSE(pu.duration, 5.0f, 0.01);
    BOOST_TEST(pu.renderId == -1, "El renderId por defecto debe ser -1");
}

// ============================================================================
// TEST 2: Creación de PowerUp con constructor parametrizado
// ============================================================================
BOOST_AUTO_TEST_CASE(test_powerup_custom_creation) {
    // Arrange & Act
    PowerUp pu(PowerUpType::ExtraLife, 1.0f, 0.0f);
    
    // Assert
    BOOST_TEST(pu.type == PowerUpType::ExtraLife, "El tipo debe ser ExtraLife");
    BOOST_CHECK_CLOSE(pu.value, 1.0f, 0.01);
    BOOST_CHECK_CLOSE(pu.duration, 0.0f, 0.01);
}

// ============================================================================
// TEST 3: TimeBonus añade tiempo correctamente al GameTimer
// ============================================================================
BOOST_AUTO_TEST_CASE(test_timeBonus_adds_time) {
    // Arrange
    entt::registry registry;
    PowerUpSystem system;
    
    // Crear entidad de jugador
    auto player = registry.create();
    registry.emplace<Player>(player);
    registry.emplace<Position>(player, 100.0f, 100.0f);
    registry.emplace<Size>(player, 32.0f, 32.0f);
    
    // Crear entidad de GameTimer
    auto timerEntity = registry.create();
    registry.emplace<GameTimer>(timerEntity, 30.0f);
    
    // Crear power-up TimeBonus
    auto powerupEntity = registry.create();
    registry.emplace<PowerUp>(powerupEntity, PowerUpType::TimeBonus, 15.0f, 0.0f);
    registry.emplace<Position>(powerupEntity, 100.0f, 100.0f); // Misma posición que el jugador
    registry.emplace<Size>(powerupEntity, 20.0f, 20.0f);
    
    // Act - Actualizar sistema (debe detectar colisión y aplicar el power-up)
    system.update(registry);
    
    // Assert - Verificar que el tiempo se añadió
    auto& timer = registry.get<GameTimer>(timerEntity);
    BOOST_CHECK_CLOSE(timer.remaining, 45.0f, 0.01);
    BOOST_CHECK_CLOSE(timer.added, 15.0f, 0.01);
    
    // Verificar que el power-up fue destruido
    BOOST_TEST(!registry.valid(powerupEntity), 
               "El power-up debe ser destruido después de recogerlo");
}

// ============================================================================
// TEST 4: ExtraLife añade vida al jugador
// ============================================================================
BOOST_AUTO_TEST_CASE(test_extraLife_adds_life) {
    // Arrange
    entt::registry registry;
    PowerUpSystem system;
    
    // Crear jugador con 3 vidas
    auto player = registry.create();
    registry.emplace<Player>(player);
    registry.emplace<Position>(player, 100.0f, 100.0f);
    registry.emplace<Size>(player, 32.0f, 32.0f);
    registry.emplace<Lives>(player, 3);
    
    // Crear power-up ExtraLife
    auto powerupEntity = registry.create();
    registry.emplace<PowerUp>(powerupEntity, PowerUpType::ExtraLife, 1.0f, 0.0f);
    registry.emplace<Position>(powerupEntity, 100.0f, 100.0f);
    registry.emplace<Size>(powerupEntity, 20.0f, 20.0f);
    
    // Act
    system.update(registry);
    
    // Assert
    auto& lives = registry.get<Lives>(player);
    BOOST_TEST(lives.value == 4, "El jugador debe tener 4 vidas después de recoger ExtraLife");
}

// ============================================================================
// TEST 5: ExtraLife respeta el límite máximo de 5 vidas
// ============================================================================
BOOST_AUTO_TEST_CASE(test_extraLife_respects_max_lives) {
    // Arrange
    entt::registry registry;
    PowerUpSystem system;
    
    // Crear jugador con 5 vidas (máximo)
    auto player = registry.create();
    registry.emplace<Player>(player);
    registry.emplace<Position>(player, 100.0f, 100.0f);
    registry.emplace<Size>(player, 32.0f, 32.0f);
    registry.emplace<Lives>(player, 5);
    
    // Crear power-up ExtraLife
    auto powerupEntity = registry.create();
    registry.emplace<PowerUp>(powerupEntity, PowerUpType::ExtraLife, 1.0f, 0.0f);
    registry.emplace<Position>(powerupEntity, 100.0f, 100.0f);
    registry.emplace<Size>(powerupEntity, 20.0f, 20.0f);
    
    // Act
    system.update(registry);
    
    // Assert
    auto& lives = registry.get<Lives>(player);
    BOOST_TEST(lives.value == 5, "El jugador debe seguir con 5 vidas (máximo)");
}

// ============================================================================
// TEST 6: Shield añade componente Shield al jugador
// ============================================================================
BOOST_AUTO_TEST_CASE(test_shield_adds_component) {
    // Arrange
    entt::registry registry;
    PowerUpSystem system;
    
    // Crear jugador
    auto player = registry.create();
    registry.emplace<Player>(player);
    registry.emplace<Position>(player, 100.0f, 100.0f);
    registry.emplace<Size>(player, 32.0f, 32.0f);
    
    // Verificar que no tiene Shield
    BOOST_TEST(!registry.all_of<Shield>(player), 
               "El jugador no debe tener Shield inicialmente");
    
    // Crear power-up Shield
    auto powerupEntity = registry.create();
    registry.emplace<PowerUp>(powerupEntity, PowerUpType::Shield, 0.0f, 8.0f);
    registry.emplace<Position>(powerupEntity, 100.0f, 100.0f);
    registry.emplace<Size>(powerupEntity, 20.0f, 20.0f);
    
    // Act
    system.update(registry);
    
    // Assert - Verificar que ahora tiene Shield
    BOOST_TEST(registry.all_of<Shield>(player), 
               "El jugador debe tener Shield después de recogerlo");
    auto& shield = registry.get<Shield>(player);
    BOOST_CHECK_CLOSE(shield.remaining, 8.0f, 0.01);
}

// ============================================================================
// TEST 7: Shield se resetea si ya existe
// ============================================================================
BOOST_AUTO_TEST_CASE(test_shield_resets_duration) {
    // Arrange
    entt::registry registry;
    PowerUpSystem system;
    
    // Crear jugador con Shield existente (2 segundos restantes)
    auto player = registry.create();
    registry.emplace<Player>(player);
    registry.emplace<Position>(player, 100.0f, 100.0f);
    registry.emplace<Size>(player, 32.0f, 32.0f);
    registry.emplace<Shield>(player, 2.0f);
    
    // Crear power-up Shield
    auto powerupEntity = registry.create();
    registry.emplace<PowerUp>(powerupEntity, PowerUpType::Shield, 0.0f, 10.0f);
    registry.emplace<Position>(powerupEntity, 100.0f, 100.0f);
    registry.emplace<Size>(powerupEntity, 20.0f, 20.0f);
    
    // Act
    system.update(registry);
    
    // Assert
    auto& shield = registry.get<Shield>(player);
    BOOST_CHECK_CLOSE(shield.remaining, 10.0f, 0.01);
}

// ============================================================================
// TEST 8: Shield se elimina cuando el tiempo expira
// ============================================================================
BOOST_AUTO_TEST_CASE(test_shield_expires) {
    // Arrange
    entt::registry registry;
    PowerUpSystem system;
    
    // Crear jugador con Shield de 1 segundo
    auto player = registry.create();
    registry.emplace<Player>(player);
    registry.emplace<Shield>(player, 1.0f);
    
    // Act - Simular paso de 0.5 segundos
    system.updateShields(registry, 0.5f);
    
    // Assert
    BOOST_TEST(registry.all_of<Shield>(player), 
               "El Shield debe seguir activo después de 0.5s");
    auto& shield1 = registry.get<Shield>(player);
    BOOST_CHECK_CLOSE(shield1.remaining, 0.5f, 0.01);
    
    // Act - Simular paso de otros 0.6 segundos (total 1.1s)
    system.updateShields(registry, 0.6f);
    
    // Assert
    BOOST_TEST(!registry.all_of<Shield>(player), 
               "El Shield debe eliminarse después de expirar");
}

// ============================================================================
// TEST 9: ScoreMultiplier añade componente al jugador
// ============================================================================
BOOST_AUTO_TEST_CASE(test_scoreMultiplier_adds_component) {
    // Arrange
    entt::registry registry;
    PowerUpSystem system;
    
    // Crear jugador
    auto player = registry.create();
    registry.emplace<Player>(player);
    registry.emplace<Position>(player, 100.0f, 100.0f);
    registry.emplace<Size>(player, 32.0f, 32.0f);
    
    // Crear power-up ScoreMultiplier
    auto powerupEntity = registry.create();
    registry.emplace<PowerUp>(powerupEntity, PowerUpType::ScoreMultiplier, 3.0f, 10.0f);
    registry.emplace<Position>(powerupEntity, 100.0f, 100.0f);
    registry.emplace<Size>(powerupEntity, 20.0f, 20.0f);
    
    // Act
    system.update(registry);
    
    // Assert
    BOOST_TEST(registry.all_of<ScoreMultiplier>(player), 
               "El jugador debe tener ScoreMultiplier");
    auto& multiplier = registry.get<ScoreMultiplier>(player);
    BOOST_CHECK_CLOSE(multiplier.multiplier, 3.0f, 0.01);
    BOOST_CHECK_CLOSE(multiplier.remaining, 10.0f, 0.01);
}

// ============================================================================
// TEST 10: ScoreMultiplier se resetea si ya existe
// ============================================================================
BOOST_AUTO_TEST_CASE(test_scoreMultiplier_resets_duration) {
    // Arrange
    entt::registry registry;
    PowerUpSystem system;
    
    // Crear jugador con ScoreMultiplier existente
    auto player = registry.create();
    registry.emplace<Player>(player);
    registry.emplace<Position>(player, 100.0f, 100.0f);
    registry.emplace<Size>(player, 32.0f, 32.0f);
    registry.emplace<ScoreMultiplier>(player, 2.0f, 2.0f);
    
    // Crear power-up ScoreMultiplier
    auto powerupEntity = registry.create();
    registry.emplace<PowerUp>(powerupEntity, PowerUpType::ScoreMultiplier, 5.0f, 15.0f);
    registry.emplace<Position>(powerupEntity, 100.0f, 100.0f);
    registry.emplace<Size>(powerupEntity, 20.0f, 20.0f);
    
    // Act
    system.update(registry);
    
    // Assert
    auto& multiplier = registry.get<ScoreMultiplier>(player);
    BOOST_CHECK_CLOSE(multiplier.remaining, 15.0f, 0.01);
}

// ============================================================================
// TEST 11: Power-up no se recoge si no hay colisión
// ============================================================================
BOOST_AUTO_TEST_CASE(test_powerup_no_collision) {
    // Arrange
    entt::registry registry;
    PowerUpSystem system;
    
    // Crear jugador en una posición
    auto player = registry.create();
    registry.emplace<Player>(player);
    registry.emplace<Position>(player, 100.0f, 100.0f);
    registry.emplace<Size>(player, 32.0f, 32.0f);
    registry.emplace<Lives>(player, 3);
    
    // Crear power-up en una posición diferente (sin colisión)
    auto powerupEntity = registry.create();
    registry.emplace<PowerUp>(powerupEntity, PowerUpType::ExtraLife, 1.0f, 0.0f);
    registry.emplace<Position>(powerupEntity, 500.0f, 500.0f); // Lejos del jugador
    registry.emplace<Size>(powerupEntity, 20.0f, 20.0f);
    
    // Act
    system.update(registry);
    
    // Assert - El power-up debe seguir existiendo
    BOOST_TEST(registry.valid(powerupEntity), 
               "El power-up debe seguir existiendo sin colisión");
    
    // Las vidas no deben cambiar
    auto& lives = registry.get<Lives>(player);
    BOOST_TEST(lives.value == 3, "Las vidas no deben cambiar sin colisión");
}

// ============================================================================
// TEST 12: Múltiples power-ups TimeBonus se acumulan correctamente
// ============================================================================
BOOST_AUTO_TEST_CASE(test_multiple_timebonus_accumulate) {
    // Arrange
    entt::registry registry;
    PowerUpSystem system;
    
    // Crear jugador
    auto player = registry.create();
    registry.emplace<Player>(player);
    registry.emplace<Position>(player, 100.0f, 100.0f);
    registry.emplace<Size>(player, 32.0f, 32.0f);
    
    // Crear GameTimer
    auto timerEntity = registry.create();
    registry.emplace<GameTimer>(timerEntity, 30.0f);
    
    // Crear primer power-up TimeBonus
    auto powerup1 = registry.create();
    registry.emplace<PowerUp>(powerup1, PowerUpType::TimeBonus, 10.0f, 0.0f);
    registry.emplace<Position>(powerup1, 100.0f, 100.0f);
    registry.emplace<Size>(powerup1, 20.0f, 20.0f);
    
    // Act
    system.update(registry);
    
    // Arrange - Crear segundo power-up TimeBonus
    auto powerup2 = registry.create();
    registry.emplace<PowerUp>(powerup2, PowerUpType::TimeBonus, 15.0f, 0.0f);
    registry.emplace<Position>(powerup2, 100.0f, 100.0f);
    registry.emplace<Size>(powerup2, 20.0f, 20.0f);
    
    // Act
    system.update(registry);
    
    // Assert
    auto& timer = registry.get<GameTimer>(timerEntity);
    BOOST_CHECK_CLOSE(timer.remaining, 55.0f, 0.01);
    BOOST_CHECK_CLOSE(timer.added, 25.0f, 0.01);
}

// ============================================================================
// TEST 13: ExtraLife añade múltiples vidas sin exceder el máximo
// ============================================================================
BOOST_AUTO_TEST_CASE(test_extraLife_multiple_values) {
    // Arrange
    entt::registry registry;
    PowerUpSystem system;
    
    // Crear jugador con 2 vidas
    auto player = registry.create();
    registry.emplace<Player>(player);
    registry.emplace<Position>(player, 100.0f, 100.0f);
    registry.emplace<Size>(player, 32.0f, 32.0f);
    registry.emplace<Lives>(player, 2);
    
    // Crear power-up que da 4 vidas (pero debería limitarse a llegar a 5 máximo)
    auto powerupEntity = registry.create();
    registry.emplace<PowerUp>(powerupEntity, PowerUpType::ExtraLife, 4.0f, 0.0f);
    registry.emplace<Position>(powerupEntity, 100.0f, 100.0f);
    registry.emplace<Size>(powerupEntity, 20.0f, 20.0f);
    
    // Act
    system.update(registry);
    
    // Assert
    auto& lives = registry.get<Lives>(player);
    BOOST_TEST(lives.value == 5, "Las vidas deben limitarse a 5 (máximo)");
}

BOOST_AUTO_TEST_SUITE_END()
