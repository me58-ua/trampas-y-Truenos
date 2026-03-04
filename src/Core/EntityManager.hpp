#pragma once

#include <entt.hpp>

// Wrapper opcional alrededor de entt::registry
// Puedes usarlo directamente o crear funcionalidades adicionales aquí

class EntityManager {
public:
    EntityManager() = default;
    ~EntityManager() = default;
    
    // No copiable
    EntityManager(const EntityManager&) = delete;
    EntityManager& operator=(const EntityManager&) = delete;
    
    // Obtener referencia al registry
    entt::registry& getRegistry() {
        return registry;
    }
    
    const entt::registry& getRegistry() const {
        return registry;
    }
    
    // Métodos de conveniencia (opcional)
    entt::entity createEntity() {
        return registry.create();
    }
    
    void destroyEntity(entt::entity entity) {
        registry.destroy(entity);
    }
    
    void clear() {
        registry.clear();
    }
    
private:
    entt::registry registry;
};
