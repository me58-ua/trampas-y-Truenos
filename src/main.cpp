#ifdef __EMSCRIPTEN__
    #include <emscripten/emscripten.h>
#endif

extern "C" {
    #include <raylib.h>
}

#include "Core/StateMachine.hpp"
#include "States/LogoState.hpp"
#include "Systems/AudioSystem.hpp"
#include "i18n.hpp"
// Includes necesarios para I18N 
#include <iostream>
#include <cstdlib>
#include <sys/stat.h>


// Variables globales necesarias para el game loop web
static StateMachine* g_stateMachine = nullptr;
static float g_deltaTime = 0.0f;

// Función que se ejecuta cada frame
void GameLoop() {
    if (g_stateMachine == nullptr) return;
    
    g_deltaTime = GetFrameTime();
    g_stateMachine->handle_state_changes(g_deltaTime);
    g_stateMachine->getCurrentState()->handleInput();
    g_stateMachine->getCurrentState()->update(g_deltaTime);
    g_stateMachine->getCurrentState()->render();
    
    // En web, cancelar el loop cuando el juego termina
    #ifdef __EMSCRIPTEN__
    if (g_stateMachine->is_game_ending()) {
        emscripten_cancel_main_loop();
    }
    #endif
}


int main() {
#ifdef ENABLE_I18N
    // Configuración de localización para I18N
    setlocale(LC_ALL, "");
    
    // Intentar múltiples ubicaciones para las traducciones
    const char* locale_dirs[] = {
        "./locale",                    // Desarrollo: directorio local
        "../locale",                   // Desarrollo: un nivel arriba (si estás en build/)
        LOCALE_DIR,                    // Instalación: definido en CMake
        "/usr/share/locale",           // Sistema: ubicación estándar Linux
        "/usr/local/share/locale",     // Sistema: instalación local
        nullptr
    };
    
    const char* selected_locale_dir = nullptr;
    struct stat info;
    
    // Buscar el primer directorio que exista
    for (int i = 0; locale_dirs[i] != nullptr; i++) {
        if (stat(locale_dirs[i], &info) == 0 && S_ISDIR(info.st_mode)) {
            selected_locale_dir = locale_dirs[i];
            break;
        }
    }
    
    // Si no se encuentra ninguno, usar el de desarrollo como fallback
    if (selected_locale_dir == nullptr) {
        selected_locale_dir = "./locale";
    }
    
    bindtextdomain("trampastruenos", selected_locale_dir);
    bind_textdomain_codeset("trampastruenos", "UTF-8");
    textdomain("trampastruenos");
#endif

    InitWindow(450, 800, _("Trampas y Truenos"));
    AudioSystem::getInstance().init();
    SetTargetFPS(60);

    StateMachine state_machine;
    state_machine.add_state(std::make_unique<LogoState>(), false);
    state_machine.handle_state_changes(g_deltaTime);
    
    g_stateMachine = &state_machine;
    
    #ifdef __EMSCRIPTEN__
        // En web: registrar callback para cada frame
        // Parámetros: función, FPS (0=usar requestAnimationFrame), simula loop infinito
        emscripten_set_main_loop(GameLoop, 0, 1);
    #else
        // En desktop: bucle tradicional
        while (!WindowShouldClose() && !state_machine.is_game_ending()) {
            GameLoop();
        }
    #endif

    AudioSystem::getInstance().shutdown();
    CloseWindow();
    return 0;
}