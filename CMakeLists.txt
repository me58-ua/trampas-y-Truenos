cmake_minimum_required(VERSION 3.14)
project(TrampasTruenos LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Habilitar testing con CTest
include(CTest)
enable_testing()

# Directorios
set(SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(VENDOR_DIR "${CMAKE_CURRENT_SOURCE_DIR}/vendor")

# Archivos fuente
file(GLOB_RECURSE SRC_FILES "${SRC_DIR}/*.cpp")

# Archivo de recursos para Windows (icono del ejecutable)
if(WIN32)
    set(RC_FILE "${CMAKE_CURRENT_SOURCE_DIR}/src/resources.rc")
    list(APPEND SRC_FILES ${RC_FILE})
endif()

# Definir ejecutable
add_executable(${PROJECT_NAME} ${SRC_FILES})

# Ocultar consola en Windows (aplicación GUI)
if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
endif()

# ==========================================
# INTERNACIONALIZACIÓN (I18N) CON GETTEXT
# ==========================================

# Buscar libintl (gettext)
find_package(Intl)

if(Intl_FOUND)
    message(STATUS "Libintl encontrado - I18N habilitado")
    target_include_directories(${PROJECT_NAME} PRIVATE ${Intl_INCLUDE_DIRS})
    target_link_libraries(${PROJECT_NAME} PRIVATE ${Intl_LIBRARIES})
    target_compile_definitions(${PROJECT_NAME} PRIVATE ENABLE_I18N)
    
    # Definir directorio de locales en tiempo de compilación
    # Para desarrollo: usa ./locale relativo
    # Para instalación: usa CMAKE_INSTALL_PREFIX/share/locale
    if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
        set(LOCALE_INSTALL_DIR "${CMAKE_INSTALL_PREFIX}/share/locale")
    else()
        set(LOCALE_INSTALL_DIR "${CMAKE_INSTALL_PREFIX}/share/locale")
    endif()
    
    target_compile_definitions(${PROJECT_NAME} PRIVATE 
        LOCALE_DIR="${LOCALE_INSTALL_DIR}")
    
    message(STATUS "Directorio de locales: ${LOCALE_INSTALL_DIR}")
    
    # Comando personalizado: Extraer textos traducibles
    add_custom_target(extract-messages
        COMMAND xgettext --keyword=_ --keyword=N_ --keyword=C_:1c,2 
                --language=C++ --from-code=UTF-8 
                --package-name="Trampas y Truenos"
                --package-version="1.2.0"
                --msgid-bugs-address="nc25@alu.ua.es"
                --copyright-holder="Naoufal Charafat"
                --output=locale/trampastruenos.pot
                --add-comments=TRANSLATORS:
                ${SRC_FILES}
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        COMMENT "Extrayendo textos traducibles a trampastruenos.pot..."
    )
    
    # Comando personalizado: Compilar traducciones .po a .mo
    file(GLOB PO_FILES "${CMAKE_CURRENT_SOURCE_DIR}/locale/*/LC_MESSAGES/*.po")
    foreach(PO_FILE ${PO_FILES})
        get_filename_component(PO_DIR ${PO_FILE} DIRECTORY)
        get_filename_component(PO_NAME ${PO_FILE} NAME_WE)
        set(MO_FILE "${PO_DIR}/${PO_NAME}.mo")
        
        add_custom_command(
            OUTPUT ${MO_FILE}
            COMMAND msgfmt -o ${MO_FILE} ${PO_FILE}
            DEPENDS ${PO_FILE}
            COMMENT "Compilando ${PO_FILE} a ${MO_FILE}"
        )
        list(APPEND MO_FILES ${MO_FILE})
    endforeach()
    
    if(MO_FILES)
        add_custom_target(compile-translations ALL DEPENDS ${MO_FILES})
        
        # Copiar archivos de traducción al directorio de build para desarrollo
        add_custom_command(TARGET compile-translations POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/locale"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/locale"
            COMMENT "Copiando traducciones al directorio de build..."
        )
    endif()
    
    # Instalar traducciones
    install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/locale/" 
            DESTINATION "share/locale"
            FILES_MATCHING PATTERN "*.mo")
else()
    message(WARNING "Libintl NO encontrado - I18N deshabilitado. Instala gettext para habilitar traducciones.")
endif()


# Configuración de Raylib e Includes
target_include_directories(${PROJECT_NAME} PRIVATE "${VENDOR_DIR}/include" "${SRC_DIR}")

# Detección de Sistema Operativo para Librerías
if(WIN32)
    message(STATUS "Configurando para Windows...")
    
    # Busca en vendor/lib/windows
    find_library(RAYLIB_LIB NAMES raylib libraylib PATHS "${VENDOR_DIR}/lib/windows" NO_DEFAULT_PATH)
    
    if(NOT RAYLIB_LIB)
        message(FATAL_ERROR "No se encontró la librería de Raylib para Windows en vendor/lib/windows. Asegúrate de poner 'libraylib.a' (versión MinGW) en esa carpeta.")
    endif()

    target_link_libraries(${PROJECT_NAME} PRIVATE ${RAYLIB_LIB} winmm kernel32 opengl32 gdi32 user32 shell32)

# --- EMSCRIPTEN (WEB) ---
elseif(EMSCRIPTEN)
    message(STATUS "Configurando para Web (Emscripten)...")
    
    # Especificar ruta directa (find_library no funciona bien con cross-compile)
    set(RAYLIB_LIB "${VENDOR_DIR}/lib/emscripten/libraylib.a")
    
    if(NOT EXISTS "${RAYLIB_LIB}")
        message(FATAL_ERROR "No se encontró libraylib.a para Emscripten en vendor/lib/emscripten")
    endif()

    target_link_libraries(${PROJECT_NAME} PRIVATE ${RAYLIB_LIB})
    
    # Flags de Emscripten para el linker
    set_target_properties(${PROJECT_NAME} PROPERTIES
        SUFFIX ".html"
        LINK_FLAGS "-s USE_GLFW=3 -s ASYNCIFY -s TOTAL_MEMORY=134217728 -s ALLOW_MEMORY_GROWTH=1 -s STACK_SIZE=1048576 -s EXPORTED_RUNTIME_METHODS=['ccall','cwrap','HEAPF32'] -s EXPORTED_FUNCTIONS=['_main','_malloc','_free'] --preload-file ${CMAKE_CURRENT_SOURCE_DIR}/assets@/assets --shell-file ${CMAKE_CURRENT_SOURCE_DIR}/web/shell.html"
    )
    
    # Copiar favicon al directorio de build web
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        "${CMAKE_CURRENT_SOURCE_DIR}/assets/icons/favicon.ico"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/favicon.ico"
    )


elseif(UNIX)
    message(STATUS "Configurando para Linux...")
    
    # Busca en vendor/lib/linux
    find_library(RAYLIB_LIB NAMES raylib libraylib PATHS "${VENDOR_DIR}/lib/linux" NO_DEFAULT_PATH)
    
    if(NOT RAYLIB_LIB)
        message(FATAL_ERROR "No se encontró la librería de Raylib para Linux en vendor/lib/linux. Asegúrate de mover tu librería actual ahí.")
    endif()

    # Librerías del sistema necesarias para Raylib en Linux
    target_link_libraries(${PROJECT_NAME} PRIVATE ${RAYLIB_LIB} GL m pthread dl rt X11)


endif()

# Copiar assets al directorio de construcción
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_CURRENT_SOURCE_DIR}/assets"
    "$<TARGET_FILE_DIR:${PROJECT_NAME}>/assets"
    COMMENT "Copiando assets..."
)

# ==========================================
# INSTALACIÓN Y EMPAQUETADO (CPack)
# ==========================================
install(TARGETS ${PROJECT_NAME} DESTINATION bin)
install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/assets" DESTINATION share/${PROJECT_NAME})

include(InstallRequiredSystemLibraries)
set(CPACK_PACKAGE_NAME "TrampasTruenos")
set(CPACK_PACKAGE_VENDOR "Naoufal Charafat")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Juego de plataformas en C++ y Raylib")
set(CPACK_PACKAGE_VERSION "1.1.0")

if(WIN32)
    set(CPACK_GENERATOR "NSIS")
    set(CPACK_NSIS_DISPLAY_NAME "Trampas y Truenos")
elseif(UNIX AND NOT APPLE)
    set(CPACK_GENERATOR "DEB")
    set(CPACK_DEBIAN_PACKAGE_MAINTAINER "Naoufal Charafat <nc25@alu.ua.es>")
    set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
endif()

include(CPack)

# Habilitar testing con CTest
enable_testing()

# Incluir el subdirectorio de tests
add_subdirectory(tests)

message(STATUS "CTest habilitado. Usa 'ctest' o 'make test' para ejecutar los tests.")
