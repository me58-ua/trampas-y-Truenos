# Documentacion del Hito 1

### 1. Introducción

**Trampas y Truenos** es un videojuego 2D de plataformas tipo "infinite runner" vertical desarrollado con raylib. El jugador debe saltar entre plataformas que descienden constantemente, evitando enemigos y acumulando puntos antes de que se agote el tiempo.

---

### 2. GDD básico

#### 2.1 Resumen del juego

**Mecánica Principal:**
- Plataformas con scroll descendente a 200px/s con generación procedural (espaciado vertical: 100px)
- Enemigos circulares rojos que patrullan horizontalmente sobre las plataformas
- Timer de 30 segundos y sistema de puntuación basado en supervivencia
- Colisión con enemigos: es un gameover
- Game Over por caída fuera de pantalla, tiempo agotado o colision con enemigo.

**Controles:**
- **Teclado:** Flechas (movimiento), Espacio (salto)
- **Gamepad:** Stick izquierdo (movimiento), Botón A (salto)

#### 2.2 Historia y ambientación

Mundo de fantasía gótica donde el jugador escapa de una tormenta eléctrica ascendente. Las plataformas son ruinas antiguas, y los enemigos representan espíritus hostiles que protegen estos territorios.
> **Nota:** En esta primera versión (v1.0.0), el juego utiliza formas geométricas simples y colores básicos. Los sprites, texturas y efectos visuales detallados están planificados para versiones futuras.

**Elementos visuales:**
- Plataformas: Tonos dorados/naranjas (120-168px ancho)
- Personaje: Rectángulo verde (en suelo/plataforma) / azul (en aire) de 20x50px
- Enemigos: Círculos rojos de 12px radio con patrullaje horizontal (24px/s)
- Fondo: Cielo azul (SKYBLUE)

#### 2.3 Componentes principales

**1. Sistema de Estados (StateMachine)**
- `LogoState`: Pantalla de bienvenida 
- `MainGameState`: Juego principal con física, bloques y enemigos
- `GameOverState`: Pantalla final con puntuación

**2. Sistema de Bloques (BlockManager)**
- Generación procedural con espaciado vertical constante (100px)
- Detección de solapamiento y ajuste horizontal automático
- Sincronización con scroll del jugador (200px/s)

**3. Sistema de Enemigos (EnemyManager)**
- Generación probabilística (50%) sobre plataformas
- Patrullaje horizontal con inversión al llegar a límites del bloque
- Detección de colisión círculo-rectángulo con el jugador
- Sistema de IDs para evitar duplicación de enemigos

**4. Personaje (Struct)**
- Física: Movimiento 200px/s, gravedad 1100px/s², salto -450px/s
- Colisiones AABB con plataformas
- Scroll sincronizado cuando está en suelo

**5. Puntuación y Timer**
- Fórmula: `(30 - tiempoRestante) * 10`
- Penalización por colisión con enemigo: game over

#### 2.4 Referencias visuales/conceptos

El juego toma inspiración de famosos infinite vertical runner games como **Icy Tower** y **Jump King**, adaptando sus mecánicas de plataformas verticales a un formato de scroll descendente con enemigos y generación procedural.

---

### 3. Estrategia de gestión de ramas

**Modelo: Git Flow**

```
main (producción)
  └── dev (integración, protegida)
       ├── feature/* (nuevas características como mecanicas-bloques, mecanicas-personaje)
       ├── release/* (preparación de versiones)
       └── hotfix/* (correcciones de bugs)
```

**Workflow:**
1. Crear rama: `git checkout -b feature/nombre-feature`
2. Desarrollar y commit
3. Push y crear Pull Request a `dev`
4. Revisión por ≥1 miembro del equipo
5. Merge tras aprobación
6. `dev` → `main` para releases

**Ventajas:**
- Código revisado antes de integrar
- `dev` siempre funcional, `main` solo estable
- Historial limpio y trazable

---

### 4. Sistema de bugtracking

**Plataforma: GitHub Issues + Projects**

**Labels de tipo:**
- 🐛 `bug`: Errores en el código
- ✨ `enhancement`: Mejoras de funcionalidades
- 🚀 `feature`o `task`: Nuevas características

**Labels de severidad (basados en Debian Bug Tracking System):**
- `critical`: Hace que software no relacionado entre sí en el sistema (o el sistema entero) falle, pérdida de datos, vulnerabilidades de seguridad
- `grave`: Hace el software inutilizable o casi inutilizable, o causa pérdida de datos
- `important`: Bug que afecta seriamente la usabilidad del software, sin hacerle completamente inútil para todo el mundo
- `normal`: Bug regular que debe ser corregido
- `minor`: Bug que no afecta a la utilidad del paquete, y
presumiblemente estrivial de arreglar.
- `wishlist`: Solicitudes de características o mejoras opcionales

**Workflow:**
1. Crear Issue con descripción detallada
2. Asignar labels de tipo y severidad
3. Asignar responsable
4. Crear rama `hotfix/nombre` 
5. Commits: `Fix: descripción (#issue-number)`
6. PR con referencia `Fixes #issue-number`
7. Cierre automático al merge

**Criterios de priorización:**
- `critical` / `grave` → Hotfix inmediato
- `important` → Alta prioridad en sprint actual
- `normal` → Prioridad media, planificado para próximo sprint
- `minor` / `wishlist` → Backlog, se atiende cuando hay disponibilidad


