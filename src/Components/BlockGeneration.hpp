#pragma once

// Componente para configurar la generación de bloques
struct BlockSpawnConfig {
    int screenWidth = 512;
    int screenHeight = 512;
    
    float spawnThreshold = 50.0f;      // threshold para generar nuevo bloque
    int verticalSpacing = 100;         // Espaciado vertical entre bloques
    
    // Tamaños de tiles
    int tileWidth = 48;
    int tileHeight = 24;
    
    // Rangos de ancho de plataformas
    float minPlatformWidth = 120.0f;   // tileW * 2.5f
    float maxPlatformWidth = 180.0f;   // allow up to 180px platforms (3 x 60px segments)
    
    // Offsets horizontales
    float minHorizontalOffset = 120.0f;
    float maxHorizontalOffset = 250.0f;
    float minSafeHorizontalGap = 30.0f;
    
    // Contadores
    int nextBlockId = 0;
    
    BlockSpawnConfig() = default;
    BlockSpawnConfig(int w, int h) : screenWidth(w), screenHeight(h) {}
};

struct EnemySpawnConfig {
    float spawnProbability = 0.5f;  // 50% de probabilidad de generar enemigo
    float enemyRadius = 12.0f;
    float enemySpeed = 24.0f;
    
    EnemySpawnConfig() = default;
    explicit EnemySpawnConfig(float prob) : spawnProbability(prob) {}
};
