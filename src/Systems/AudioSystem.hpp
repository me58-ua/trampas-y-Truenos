#pragma once

#define RL_NO_WIN32
#define WIN32_LEAN_AND_MEAN
#include <raylib.h>

#include <string>

// Sistema de audio centralizado (Singleton)
// Maneja la carga, reproducción y descarga de todos los sonidos del juego
class AudioSystem {
public:
    // ===== SINGLETON =====
    static AudioSystem& getInstance() {
        static AudioSystem instance;
        return instance;
    }
    
    // Prevenir copias
    AudioSystem(const AudioSystem&) = delete;
    AudioSystem& operator=(const AudioSystem&) = delete;
    
    // ===== MÉTODOS PÚBLICOS =====
    
    // Inicializar el dispositivo de audio y cargar todos los sonidos
    void init() {
        if (initialized) return;
        
        InitAudioDevice();
        
        // Cargar sonidos desde assets/sound/
        jumpSound = LoadSound("assets/sound/jump-player.mp3");
        powerUpPointsSound = LoadSound("assets/sound/power-up-points.mp3");
        powerUpExtraLiveSound = LoadSound("assets/sound/power-up-extra-live.mp3");
        powerUpTimeSound = LoadSound("assets/sound/power-up-time.mp3");
        powerUpInvincibleSound = LoadSound("assets/sound/power-up-invencible.mp3");
        collisionNegativeSound = LoadSound("assets/sound/collision-negative.mp3");
        gameOverSound = LoadSound("assets/sound/game-over.mp3");
        // Sonidos de menú
        menuMusic = LoadMusicStream("assets/sound/menu-sound.mp3");
        menuMusic.looping = true;
        thunderMusic = LoadMusicStream("assets/sound/thunder-sound.mp3");
        thunderMusic.looping = true;
        buttonSound = LoadSound("assets/sound/button-sound.mp3");
        enterSound = LoadSound("assets/sound/enter-sound.mp3");

        // Sonido ambiente del logo
        logoMusic = LoadMusicStream("assets/sound/logo-sound.mp3");
        logoMusic.looping = true;


        // Cargar música de gameplay (4 pistas)
        gameplayMusic[0] = LoadMusicStream("assets/sound/game-bg-sound-1.mp3");
        gameplayMusic[1] = LoadMusicStream("assets/sound/game-bg-sound-2.mp3");
        gameplayMusic[2] = LoadMusicStream("assets/sound/game-bg-sound-3.mp3");
        gameplayMusic[3] = LoadMusicStream("assets/sound/game-bg-sound-4.mp3");

        // Configurar loop para todas
        for (int i = 0; i < 4; i++) {
            gameplayMusic[i].looping = true;
        }

        currentGameplayTrack = -1; // Ninguna pista activa
        nextGameplayTrack = 0; 

        initialized = true;
    }
    
    // Liberar recursos de audio
    void shutdown() {
        if (!initialized) return;
        
        UnloadSound(jumpSound);
        UnloadSound(powerUpPointsSound);
        UnloadSound(powerUpExtraLiveSound);
        UnloadSound(powerUpTimeSound);
        UnloadSound(powerUpInvincibleSound);
        UnloadSound(collisionNegativeSound);
        UnloadSound(gameOverSound);
        UnloadMusicStream(menuMusic);
        UnloadMusicStream(thunderMusic);
        UnloadSound(buttonSound);
        UnloadSound(enterSound);
        UnloadMusicStream(logoMusic);

        // Liberar música de gameplay
        for (int i = 0; i < 4; i++) {
            UnloadMusicStream(gameplayMusic[i]);
        }
        
        CloseAudioDevice();
        
        initialized = false;
    }

    // ===== MÚSICA DE GAMEPLAY (ALEATORIA) =====
    void playGameplayMusic() {
        if (initialized) {
            // Usar la siguiente pista en la secuencia
            currentGameplayTrack = nextGameplayTrack;
            
            // Avanzar para la próxima vez (0 → 1 → 2 → 3 → 0...)
            nextGameplayTrack = (nextGameplayTrack + 1) % 4;
            
            PlayMusicStream(gameplayMusic[currentGameplayTrack]);
            SetMusicVolume(gameplayMusic[currentGameplayTrack], 0.3f);
        }
    }

    void updateGameplayMusic() {
        if (initialized && currentGameplayTrack >= 0) {
            UpdateMusicStream(gameplayMusic[currentGameplayTrack]);
        }
    }

    void stopGameplayMusic() {
        if (initialized && currentGameplayTrack >= 0) {
            StopMusicStream(gameplayMusic[currentGameplayTrack]);
            currentGameplayTrack = -1;
        }
    }

    void pauseGameplayMusic() {
        if (initialized && currentGameplayTrack >= 0) {
            PauseMusicStream(gameplayMusic[currentGameplayTrack]);
        }
    }
    
    void resumeGameplayMusic() {
        if (initialized && currentGameplayTrack >= 0) {
            ResumeMusicStream(gameplayMusic[currentGameplayTrack]);
        }
    }
    
    // ===== REPRODUCCIÓN DE SONIDOS =====

    void playJump() {
        if (initialized) PlaySound(jumpSound);
    }
    
    void playPowerUpPoints() {
        if (initialized) PlaySound(powerUpPointsSound);
    }
    
    void playPowerUpExtraLive() {
        if (initialized) PlaySound(powerUpExtraLiveSound);
    }
    
    void playPowerUpTime() {
        if (initialized) PlaySound(powerUpTimeSound);
    }
    
    void playPowerUpInvincible() {
        if (initialized) PlaySound(powerUpInvincibleSound);
    }
    
    void playCollisionNegative() {
        if (initialized) PlaySound(collisionNegativeSound);
    }
    
    void playGameOver() {
        if (initialized) PlaySound(gameOverSound);
    }

        // ===== MÚSICA DE PANTALLA DE LOGO =====
    void playLogoMusic() {
        if (initialized) {
            PlayMusicStream(logoMusic);
            SetMusicVolume(logoMusic, 0.4f);
        }
    }

    void updateLogoMusic() {
        if (initialized) {
            UpdateMusicStream(logoMusic);
        }
    }

    void stopLogoMusic() {
        if (initialized) {
            StopMusicStream(logoMusic);
        }
    }
    
    // ===== MÚSICA DE PANTALLA DE MENÚ =====
    void playMenuMusic() {
        if (initialized) {
            PlayMusicStream(menuMusic);
            SetMusicVolume(menuMusic, 0.3f); // Volumen al 30%
        }
    }
    void updateMenuMusic() {
        if (initialized) {
            UpdateMusicStream(menuMusic);
        }
    }
    void stopMenuMusic() {
        if (initialized) {
            StopMusicStream(menuMusic);
        }
    }
    bool isMenuMusicPlaying() {
        return initialized && IsMusicStreamPlaying(menuMusic);
    }

    // ===== MÚSICA DE TRUENOS =====
    void playThunderMusic() {
        if (initialized) {
            PlayMusicStream(thunderMusic);
            SetMusicVolume(thunderMusic, 0.5f); // Volumen al 50% para que no tape la música
        }
    }

    void updateThunderMusic() {
        if (initialized) {
            UpdateMusicStream(thunderMusic);
        }
    }

    void stopThunderMusic() {
        if (initialized) {
            StopMusicStream(thunderMusic);
        }
    }

    void pauseThunderMusic() {
        if (initialized) {
            PauseMusicStream(thunderMusic);
        }
    }

    void resumeThunderMusic() {
        if (initialized) {
            ResumeMusicStream(thunderMusic);
        }
    }


    // ===== SONIDOS DE UI =====

    void playButtonSound() {
        if (initialized) PlaySound(buttonSound);
    }
    void playEnterSound() {
        if (initialized) PlaySound(enterSound);
    }
        
private:
    // Constructor privado (Singleton)
    AudioSystem() = default;
    ~AudioSystem() {
        shutdown();
    }
    
    // Estado
    bool initialized = false;
    
    // Sonidos del juego
    Sound jumpSound;
    Sound powerUpPointsSound;
    Sound powerUpExtraLiveSound;
    Sound powerUpTimeSound;
    Sound powerUpInvincibleSound;
    Sound collisionNegativeSound;
    Sound gameOverSound;
    
    // Sonidos de menú
    Music menuMusic;
    Music thunderMusic;
    Sound buttonSound;
    Sound enterSound;
    
    // Sonido ambiente de pantalla de logo
    Music logoMusic;

    // Música de gameplay (4 pistas)
    Music gameplayMusic[4];
    int currentGameplayTrack;
    int nextGameplayTrack = 0;
};