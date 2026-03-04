#pragma once

// Componentes de colisión

struct Collider {
    float offsetX = 0.0f;
    float offsetY = 0.0f;
    
    Collider() = default;
    Collider(float ox, float oy) : offsetX(ox), offsetY(oy) {}
};

// Colisionador de caja (usa Size implícitamente del componente Size)
struct BoxCollider : Collider {
    BoxCollider() = default;
    BoxCollider(float ox, float oy) : Collider(ox, oy) {}
};

// Colisionador circular
struct CircleCollider : Collider {
    float radius = 0.0f;
    
    CircleCollider() = default;
    explicit CircleCollider(float r) : radius(r) {}
    CircleCollider(float r, float ox, float oy) 
        : Collider(ox, oy), radius(r) {}
};
