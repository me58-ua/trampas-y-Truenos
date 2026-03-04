# CMakeLists.txt para el directorio de tests
# Suite de tests para el juego Trampas y Truenos

cmake_minimum_required(VERSION 3.14)

# Directorio de código fuente y vendor
set(SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../src")
set(VENDOR_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../vendor")

# Buscar Boost.Test framework
find_package(Boost REQUIRED COMPONENTS unit_test_framework)

# Mostrar versión de Boost para debugging
message(STATUS "Boost version: ${Boost_VERSION}")
message(STATUS "Boost include dirs: ${Boost_INCLUDE_DIRS}")

# ============================================================================
# Workaround para Boost.Test en MinGW/MSYS2
# ============================================================================
# El macro BOOST_TEST_SCOPE_SETCOLOR tiene un bug de namespace en algunas
# versiones de Boost (especialmente 1.77+) donde referencia utils::scope_setcolor
# en lugar de boost::unit_test::scope_setcolor.
# 
# SOLUCIÓN: Deshabilitar completamente el color output en Windows
if(WIN32)
    message(STATUS "Windows detectado: Aplicando workarounds críticos para Boost.Test")
    if(Boost_VERSION VERSION_GREATER_EQUAL "1.77.0")
        message(WARNING "Boost ${Boost_VERSION} tiene bug scope_setcolor en MinGW. Deshabilitando color output.")
    endif()
    
    # Aplicar definiciones de TRES maneras diferentes para asegurar que funcionen:
    
    # Método 1: Como opciones del compilador (flags globales para este directorio)
    add_compile_options(-DBOOST_TEST_NO_COLOR_OUTPUT)
    add_compile_options(-DBOOST_TEST_NO_OLD_TOOLS)
    
    # Método 2: Como definiciones globales
    add_definitions(-DBOOST_TEST_NO_COLOR_OUTPUT)
    add_definitions(-DBOOST_TEST_NO_OLD_TOOLS)
    
    # Método 3: Lista para aplicar a cada target individualmente
    set(BOOST_TEST_WORKAROUND_DEFS 
        BOOST_TEST_NO_COLOR_OUTPUT
        BOOST_TEST_NO_OLD_TOOLS
    )
    
    message(STATUS "Workarounds aplicados: BOOST_TEST_NO_COLOR_OUTPUT, BOOST_TEST_NO_OLD_TOOLS")
else()
    set(BOOST_TEST_WORKAROUND_DEFS "")
endif()

# ============================================================================
# TEST 1: Suite de Tests de PowerUps
# ============================================================================
add_executable(test_powerups test_powerups.cpp)

# Aplicar workarounds de Boost.Test si es necesario
if(BOOST_TEST_WORKAROUND_DEFS)
    target_compile_definitions(test_powerups PRIVATE ${BOOST_TEST_WORKAROUND_DEFS})
endif()

# Configurar includes
target_include_directories(test_powerups PRIVATE 
    "${VENDOR_DIR}/include" 
    "${SRC_DIR}"
)

# Configurar standard de C++
target_compile_features(test_powerups PRIVATE cxx_std_17)

# Detección de Sistema Operativo para Librerías (igual que en el proyecto principal)
if(WIN32)
    message(STATUS "Configurando tests para Windows...")
    
    find_library(RAYLIB_LIB NAMES raylib libraylib PATHS "${VENDOR_DIR}/lib/windows" NO_DEFAULT_PATH)
    
    if(NOT RAYLIB_LIB)
        message(WARNING "No se encontró Raylib para Windows en tests. Los tests de colisión podrían no compilar.")
    else()
        target_link_libraries(test_powerups PRIVATE Boost::unit_test_framework ${RAYLIB_LIB} winmm kernel32 opengl32 gdi32 user32 shell32)
    endif()
    
elseif(UNIX)
    message(STATUS "Configurando tests para Linux...")
    
    find_library(RAYLIB_LIB NAMES raylib libraylib PATHS "${VENDOR_DIR}/lib/linux" NO_DEFAULT_PATH)
    
    if(NOT RAYLIB_LIB)
        message(WARNING "No se encontró Raylib para Linux en tests. Los tests de colisión podrían no compilar.")
    else()
        target_link_libraries(test_powerups PRIVATE Boost::unit_test_framework ${RAYLIB_LIB} GL m pthread dl rt X11)
    endif()
endif()

# Registrar el test con CTest
add_test(NAME PowerUpTests COMMAND test_powerups)

# propiedades del test
set_tests_properties(PowerUpTests PROPERTIES
    TIMEOUT 60
    LABELS "powerups;gameplay;core"
)

# ============================================================================
# TEST 2: Suite de Tests del Personaje (Character/Player)
# ============================================================================
add_executable(test_character test_character.cpp)

# Aplicar workarounds de Boost.Test si es necesario
if(BOOST_TEST_WORKAROUND_DEFS)
    target_compile_definitions(test_character PRIVATE ${BOOST_TEST_WORKAROUND_DEFS})
endif()

# Configurar includes
target_include_directories(test_character PRIVATE 
    "${VENDOR_DIR}/include" 
    "${SRC_DIR}"
)
# Configurar standard de C++
target_compile_features(test_character PRIVATE cxx_std_17)
# Linkear librerías según plataforma
if(WIN32)
    if(RAYLIB_LIB)
        target_link_libraries(test_character PRIVATE Boost::unit_test_framework ${RAYLIB_LIB} winmm kernel32 opengl32 gdi32 user32 shell32)
    endif()
elseif(UNIX)
    if(RAYLIB_LIB)
        target_link_libraries(test_character PRIVATE Boost::unit_test_framework ${RAYLIB_LIB} GL m pthread dl rt X11)
    endif()
endif()
# Registrar el test con CTest
add_test(NAME CharacterTests COMMAND test_character)
# Propiedades del test
set_tests_properties(CharacterTests PROPERTIES
    TIMEOUT 60
    LABELS "character;player;physics;core"
)
# ============================================================================
# TEST 3: Suite de Tests de Spikes y Enemigos (Trampas)
# ============================================================================
add_executable(test_traps test_traps.cpp)

# Aplicar workarounds de Boost.Test si es necesario
if(BOOST_TEST_WORKAROUND_DEFS)
    target_compile_definitions(test_traps PRIVATE ${BOOST_TEST_WORKAROUND_DEFS})
endif()

# Configurar includes
target_include_directories(test_traps PRIVATE 
    "${VENDOR_DIR}/include" 
    "${SRC_DIR}"
)
# Configurar standard de C++
target_compile_features(test_traps PRIVATE cxx_std_17)
# Linkear librerías según plataforma
if(WIN32)
    if(RAYLIB_LIB)
        target_link_libraries(test_traps PRIVATE Boost::unit_test_framework ${RAYLIB_LIB} winmm kernel32 opengl32 gdi32 user32 shell32)
    endif()
elseif(UNIX)
    if(RAYLIB_LIB)
        target_link_libraries(test_traps PRIVATE Boost::unit_test_framework ${RAYLIB_LIB} GL m pthread dl rt X11)
    endif()
endif()
# Registrar el test con CTest
add_test(NAME TrapsTests COMMAND test_traps)
# Propiedades del test
set_tests_properties(TrapsTests PROPERTIES
    TIMEOUT 60
    LABELS "traps;spike;enemy;collision;gameplay;core"
)

# ============================================================================
# TEST 4: Suite de Tests de Bloques Plataforma
# ============================================================================
add_executable(test_platform_blocks test_platform_blocks.cpp)

# Aplicar workarounds de Boost.Test si es necesario
if(BOOST_TEST_WORKAROUND_DEFS)
    target_compile_definitions(test_platform_blocks PRIVATE ${BOOST_TEST_WORKAROUND_DEFS})
endif()

# Configurar includes
target_include_directories(test_platform_blocks PRIVATE 
    "${VENDOR_DIR}/include" 
    "${SRC_DIR}"
)

# Configurar standard de C++
target_compile_features(test_platform_blocks PRIVATE cxx_std_17)

# Linkear librerías según plataforma
if(WIN32)
    if(RAYLIB_LIB)
        target_link_libraries(test_platform_blocks PRIVATE Boost::unit_test_framework ${RAYLIB_LIB} winmm kernel32 opengl32 gdi32 user32 shell32)
    endif()
elseif(UNIX)
    if(RAYLIB_LIB)
        target_link_libraries(test_platform_blocks PRIVATE Boost::unit_test_framework ${RAYLIB_LIB} GL m pthread dl rt X11)
    endif()
endif()

# Registrar el test con CTest
add_test(NAME PlatformBlockTests COMMAND test_platform_blocks)

# Propiedades del test
set_tests_properties(PlatformBlockTests PROPERTIES
    TIMEOUT 60
    LABELS "platform;blocks;collision;core"
)

# ============================================================================
# Resumen de tests configurados
# ============================================================================
message(STATUS "Tests configurados:")
message(STATUS "  - test_powerups: Suite completa de tests de PowerUps (13 tests)")
message(STATUS "  - test_character: Suite completa de tests del Personaje (6 tests)")
message(STATUS "  - test_traps: Suite completa de tests de Trampas - Spikes y Enemigos (14 tests)")
message(STATUS "  - test_platform_blocks: Suite completa de tests de Bloques Plataforma (15 tests)")
