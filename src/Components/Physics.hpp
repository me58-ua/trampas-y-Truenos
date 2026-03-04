#pragma once

// Componentes relacionados con física y gravedad

struct Gravity {
    float value = 1100.0f; // Valor de gravedad
    
    Gravity() = default;
    explicit Gravity(float g) : value(g) {}
};

struct OnGround {
    bool value = false;
    
    OnGround() = default;
    explicit OnGround(bool grounded) : value(grounded) {}
};

struct Jumping {
    bool value = false;
    
    Jumping() = default;
    explicit Jumping(bool jumping) : value(jumping) {}
};

struct JumpForce {
    float value = -450.0f; // Fuerza del salto
    
    JumpForce() = default;
    explicit JumpForce(float force) : value(force) {}
};

struct HorizontalSpeed {
    float value = 200.0f; // Velocidad de movimiento horizontal
    
    HorizontalSpeed() = default;
    explicit HorizontalSpeed(float speed) : value(speed) {}
};
