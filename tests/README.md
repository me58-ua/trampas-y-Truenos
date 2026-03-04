# Suite de Tests - Trampas y Truenos

## ⚡ Migración a Boost.Test

El sistema de testing ha sido migrado de aserciones estándar a **Boost.Test**, el framework profesional de testing para C++.

### 📋 Tests Disponibles

| Test Suite | Archivo | # Tests | Componentes Probados |
|-------------|---------|---------|---------------------|
| **TrapsTests** | test_traps.cpp | 14 | Spikes, enemigos, colisiones, movimiento |
| **CharacterTests** | test_character.cpp | 6 | Jugador, física, gravedad, saltos |
| **PowerUpTests** | test_powerups.cpp | 13 | Sistema de PowerUps, colisiones, efectos |
| **PlatformBlockTests** | test_platform_blocks.cpp | 15 | Bloques, plataformas, generación, colisiones |
| **TOTAL** | | **48** | |

---

## 🔧 Requisitos

### Dependencias

#### Linux (Ubuntu/Debian):
```bash
sudo apt-get update
sudo apt-get install -y libboost-test-dev
```

#### Windows (MSYS2/MinGW):
```bash
pacman -S mingw-w64-x86_64-boost
```

---

## 🚀 Compilar y Ejecutar Tests

### Compilación

Desde la raíz del proyecto:

```bash
mkdir -p build
cd build
cmake ..
cmake --build . -j$(nproc)
```

### Ejecutar TODOS los Tests

```bash
# Desde el directorio build
ctest --output-on-failure --verbose
```

### Ejecutar Tests Específicos

```bash
# Por nombre de suite
ctest -R PowerUpTests --verbose
ctest -R CharacterTests --verbose
ctest -R TrapsTests --verbose
ctest -R PlatformBlockTests --verbose

# Ver lista de tests disponibles
ctest -N
```

### Ejecutar Tests Individuales (con opciones de Boost.Test)

```bash
# Output detallado de todos los tests
./test_character --log_level=all

# Solo mostrar tests que fallan
./test_powerups --log_level=test_suite

# Ejecutar solo un caso de test específico
./test_traps --run_test=test_spike_entity_creation

# Ejecutar solo una suite específica
./test_platform_blocks --run_test=BlockComponentSuite

# Ver todas las opciones disponibles
./test_character --help
```

---

## 📊 Estructura de Tests con Boost.Test

### Patrón AAA (Arrange-Act-Assert)

Todos los tests siguen el patrón AAA para máxima claridad:

```cpp
BOOST_AUTO_TEST_CASE(test_example) {
    // Arrange - Configuración
    entt::registry registry;
    auto entity = registry.create();
    registry.emplace<Component>(entity, value);
    
    // Act - Ejecución
    auto& component = registry.get<Component>(entity);
    component.doSomething();
    
    // Assert - Verificación
    BOOST_TEST(component.value == expectedValue);
}
```

### Macros Principales de Boost.Test

- **`BOOST_TEST(condition)`**: Aserción general
  ```cpp
  BOOST_TEST(lives.value == 3);
  ```

- **`BOOST_REQUIRE(condition)`**: Aserción crítica (detiene el test si falla)
  ```cpp
  BOOST_REQUIRE(registry.valid(entity));
  ```

- **`BOOST_CHECK_CLOSE(a, b, tolerance)`**: Comparación de punto flotante
  ```cpp
  BOOST_CHECK_CLOSE(pos.x, 100.0f, 0.01);  // Tolerancia de 0.01%
  ```

### Organización en Suites

Los tests están organizados en suites para mejor estructura:

```cpp
BOOST_AUTO_TEST_SUITE(MySuite)

BOOST_AUTO_TEST_CASE(test_one) {
    // Test 1
}

BOOST_AUTO_TEST_CASE(test_two) {
    // Test 2
}

BOOST_AUTO_TEST_SUITE_END()
```

---

## 🎯 Cobertura de Tests

### test_traps.cpp (12 tests)

**Suite SpikeTestSuite (6 tests):**
- ✅ Creación de entidades spike con componentes
- ✅ Verificación de constantes de configuración
- ✅ Tipos de spike (top y lower)
- ✅ Sistema de colisión con BoxCollider
- ✅ Sistema de scroll
- ✅ Gestión de múltiples spikes

**Suite EnemyTestSuite (8 tests):**
- ✅ Creación de entidades enemigo con componentes
- ✅ Velocidad por defecto del enemigo
- ✅ Movimiento del enemigo dentro de límites de plataforma
- ✅ Cambio de dirección al llegar al borde
- ✅ Gestión de múltiples enemigos
- ✅ Marcador EnemyProcessed en bloques
- ✅ Las vidas disminuyen al colisionar con enemigos
- ✅ Protección con escudo contra enemigos

### test_character.cpp (6 tests)
- ✅ Creación del jugador con todos los componentes
- ✅ Aplicación de gravedad
- ✅ Sistema de salto
- ✅ Prevención de doble salto
- ✅ Sistema de invulnerabilidad
- ✅ Límites de pantalla

### test_powerups.cpp (13 tests)
- ✅ Creación de PowerUps (default y personalizado)
- ✅ TimeBonus: adición de tiempo
- ✅ ExtraLife: gestión de vidas y límite máximo
- ✅ Shield: activación, reseteo y expiración
- ✅ ScoreMultiplier: aplicación y duración
- ✅ Sistema de colisión de PowerUps
- ✅ Acumulación de múltiples PowerUps

### test_platform_blocks.cpp (15 tests)
Organizados en 3 suites:

**BlockComponentSuite (5 tests):**
- ✅ Configuración de generación
- ✅ Creación de componentes
- ✅ Inicialización del sistema
- ✅ Segmentación de bloques
- ✅ Agrupación de plataformas

**BlockCollisionSuite (4 tests):**
- ✅ Sistema de scroll
- ✅ BoxCollider en bloques
- ✅ Detección AABB
- ✅ Simulación de aterrizaje

**BlockSystemSuite (6 tests):**
- ✅ Múltiples bloques
- ✅ Estados activo/inactivo
- ✅ Generación de filas
- ✅ Constantes del sistema
- ✅ Diferentes tamaños
- ✅ Posiciones negativas

---

## 🔍 CI/CD

Los tests se ejecutan automáticamente en GitHub Actions:
- ✅ **Linux (Ubuntu)**: Con `libboost-test-dev`
- ✅ **Windows (MSYS2)**: Con `mingw-w64-x86_64-boost`

Los workflows instalan automáticamente las dependencias de Boost y ejecutan todos los tests con CTest.

---

## ✨ Ventajas de Boost.Test

1. **Reportes Detallados**: Mensajes de error claros con valores reales vs esperados
2. **Macros Especializadas**: Para diferentes tipos de verificaciones
3. **Organización en Suites**: Agrupación lógica de tests relacionados
4. **Compatibilidad con CTest**: Integración perfecta con el sistema de build
5. **Estándar de Industria**: Framework profesional ampliamente usado

---

## 📚 Recursos Adicionales

- [Documentación de Boost.Test](https://www.boost.org/doc/libs/release/libs/test/)
- [CTest Documentation](https://cmake.org/cmake/help/latest/manual/ctest.1.html)
- [EnTT Documentation](https://github.com/skypjack/entt)
