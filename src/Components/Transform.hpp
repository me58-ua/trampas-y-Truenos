#pragma once

// Componentes relacionados con posición, tamaño y movimiento

struct Position {
    float x = 0.0f;
    float y = 0.0f;
    
    Position() = default;
    Position(float px, float py) : x(px), y(py) {}
};

struct Velocity {
    float x = 0.0f;
    float y = 0.0f;
    
    Velocity() = default;
    Velocity(float vx, float vy) : x(vx), y(vy) {}
};

struct Size {
    float width = 0.0f;
    float height = 0.0f;
    
    Size() = default;
    Size(float w, float h) : width(w), height(h) {}
};
