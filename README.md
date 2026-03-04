<div align="center">

# 🎮⚡ Trampas y Truenos

### *Videojuego 2D de Plataformas*

<img src="media/Logo/Logo.png" alt="Trampas y Truenos Logo" width="300" height="300">

#### 🌟 Una aventura épica de trampas, truenos y desafíos sin fin

<br>

[![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white&style=for-the-badge)](https://en.cppreference.com/w/cpp/17)
[![raylib](https://img.shields.io/badge/raylib-5.0-6B9E3E?style=for-the-badge&logo=raylib&logoColor=white)](https://www.raylib.com/)
[![EnTT](https://img.shields.io/badge/EnTT-ECS-FF6B6B?style=for-the-badge)](https://github.com/skypjack/entt)
[![CMake](https://img.shields.io/badge/CMake-3.14+-064F8C?style=for-the-badge&logo=cmake&logoColor=white)](https://cmake.org/)

[![Linux](https://img.shields.io/badge/Linux-FCC624?style=for-the-badge&logo=linux&logoColor=black)](https://www.linux.org/)
[![Windows](https://img.shields.io/badge/Windows-0078D6?style=for-the-badge&logo=windows&logoColor=white)](https://www.microsoft.com/windows)
[![MIT License](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)](LICENSE)
[![GitHub Actions](https://img.shields.io/badge/CI%2FCD-GitHub_Actions-2088FF?style=for-the-badge&logo=github-actions&logoColor=white)](https://github.com/features/actions)

---

[📖 Documentación](#-documentación) •
[🚀 Instalación](#-instalación-rápida) •
[🎮 Jugar](#-cómo-jugar) •
[🛠️ Desarrollo](#-desarrollo) •
[📦 Releases](https://github.com/Naoufal-Charafat/Trampas-y-Truenos/releases)

</div>

---

## 📋 Tabla de Contenidos

- [🎮 Acerca del Proyecto](#-acerca-del-proyecto)
- [✨ Funcionalidades](#-funcionalidades-implementadas)
- [🚀 Instalación Rápida](#-instalación-rápida)
- [🏗️ Sistema de Construcción](#️-sistema-de-construcción)
- [📦 Sistema de Empaquetado](#-sistema-de-empaquetado)
- [🤖 CI/CD con GitHub Actions](#-cicd-con-github-actions)
- [📚 Entregables del Hito 2](#-entregables-del-hito-2)
- [👥 Equipo](#-equipo-desarrollador)

---

## 🎮 Acerca del Proyecto

**Trampas y Truenos** es un videojuego 2D de plataformas desarrollado desde cero en **C++17** con la biblioteca gráfica **raylib** y arquitectura **ECS (Entity Component System)** usando **EnTT**.

<div align="center">

| 🎯 Plataformas | 🎲 Generación Procedural | ⚙️ Arquitectura ECS | 💾 Multiplataforma |
|:---:|:---:|:---:|:---:|
| Salta, esquiva y supera obstáculos dinámicos | Cada partida genera niveles únicos | Sistemas modulares y escalables | Linux + Windows |

</div>

### 🎯 Objetivo del Jugador

> Navega a través de trampas mortales y tormentas eléctricas, recolecta **power-ups**, evita **enemigos** y alcanza la máxima puntuación. ¡Cada partida es diferente!

---

## ✨ Funcionalidades Implementadas

### 🕹️ Gameplay

<table>
<tr>
<td width="50%">

#### 🦸 Sistema de Jugador
- ✅ **Sprites animados** para movimiento y salto
- ✅ **Barra de vidas** visual (máximo 5 vidas)
- ✅ **Sistema de puntuación** con timer
- ✅ **Animaciones fluidas** de personaje

</td>
<td width="50%">

#### 👾 Sistema de Enemigos
- ✅ **Enemigos patrullando** sobre plataformas
- ✅ **Sprites de enemigos** personalizados
- ✅ **IA de movimiento** horizontal
- ✅ **Colisiones con el jugador**

</td>
</tr>
<tr>
<td>

#### ⚡ Power-Ups
- ✅ **ExtraLife** — +1 vida (máx 5)
- ✅ **TimeBonus** — +tiempo extra
- ✅ **Shield** — Invencibilidad temporal
- ✅ **ScoreBonus** — Puntos extra
- ✅ **Sprites de power-ups** animados

</td>
<td>

#### 🏗️ Sistema de Plataformas
- ✅ **Plataformas compuestas** (2-3 bloques)
- ✅ **Sprites de plataformas** temáticos
- ✅ **Generación procedural** inteligente
- ✅ **Background con sprites** del gameplay

</td>
</tr>
</table>

### 🖥️ Interfaz de Usuario

| Pantalla | Características |
|:---------|:----------------|
| **🎬 Logo State** | Animación de entrada con logo del juego |
| **🏠 Menu State** | Diseño mejorado con opciones Start/Exit |
| **🎮 Game State** | HUD con vidas, puntuación y timer |
| **💀 Game Over** | Pantalla mejorada con puntuación final |

### 🌍 Internacionalización (I18N)

| Característica | Implementación |
|:---------------|:---------------|
| **🗣️ Idiomas Soportados** | Español (fuente), Inglés (en_US) |
| **🔄 Detección Automática** | Usa configuración del sistema (`LANG`) |
| **📦 Sistema de Traducción** | GNU gettext (estándar GNU/Linux) |
| **🔧 Extensible** | Fácil añadir nuevos idiomas con archivos `.po` |
| **📝 Documentación** | Guía completa en [`doc/I18N_GUIDE.md`](doc/I18N_GUIDE.md) |

> 💡 **Cambiar idioma**: Ejecuta `LANG=en_US.UTF-8 ./trampastruenos` para inglés


---

## 👥 Equipo Desarrollador

<div align="center">

| <img src="https://github.com/Naoufal-Charafat.png" width="80"> | <img src="https://github.com/me58-ua.png" width="80"> | <img src="https://github.com/juanko6.png" width="80"> | <img src="https://github.com/sbk8-ua.png" width="80"> |
|:---:|:---:|:---:|:---:|
| **Naoufal Charafat** | **Maha Essaoudi** | **Juan Gutierrez** | **Sbk8-ua** |
| Lead Developer | Co-Developer | Game Designer | QA Tester |
| [@Naoufal-Charafat](https://github.com/Naoufal-Charafat) | [@me58-ua](https://github.com/me58-ua) | [@juanko6](https://github.com/juanko6) | [@sbk8-ua](https://github.com/sbk8-ua) |

</div>

---

## 🏗️ Arquitectura Técnica

### 📊 Stack Tecnológico

```
╔══════════════════════════════════════════════════════════════╗
║                    TRAMPAS Y TRUENOS                          ║
║              🎮 Videojuego 2D Multiplataforma                 ║
╠══════════════════════════════════════════════════════════════╣
║                                                               ║
║   🔷 C++17         ━━━━━━━━━━  Lenguaje Core                 ║
║   🎨 raylib 5.0    ━━━━━━━━━━  Renderizado 2D                ║
║   🧩 EnTT          ━━━━━━━━━━  Entity Component System       ║
║   🛠️ CMake 3.14+   ━━━━━━━━━━  Sistema de Construcción       ║
║   📦 CPack         ━━━━━━━━━━  Empaquetado Multiplataforma   ║
║   ⚡ ccache        ━━━━━━━━━━  Optimización de Compilación   ║
║                                                               ║
╚══════════════════════════════════════════════════════════════╝
```

### 🏛️ Arquitectura ECS (Entity Component System)

```
src/
├── Components/          # Datos puros sin lógica
│   ├── Transform.hpp         # Posición, rotación, escala
│   ├── Physics.hpp           # Velocidad, gravedad
│   ├── Rendering.hpp         # Sprites, animaciones
│   ├── Collision.hpp         # Hitboxes
│   ├── PowerUp.hpp           # Tipos de power-ups
│   └── Gameplay.hpp          # Vidas, puntuación
│
├── Systems/             # Lógica del juego
│   ├── MovementSystem.hpp    # Control del jugador
│   ├── PhysicsSystem.hpp     # Gravedad, velocidades
│   ├── CollisionSystem.hpp   # Detección de colisiones
│   ├── RenderSystem.hpp      # Dibujado de entidades
│   ├── PowerUpSystem.hpp     # Lógica de power-ups
│   ├── EnemySpawnSystem.hpp  # Generación de enemigos
│   └── UIRenderSystem.hpp    # Interfaz de usuario
│
├── States/              # Máquina de estados
│   ├── LogoState.cpp
│   ├── MenuState.cpp
│   ├── MainGameState.cpp
│   └── GameOverState.cpp
│
└── Core/                # Núcleo del engine
    ├── EntityManager.hpp
    └── StateMachine.cpp
```

---

## 🚀 Instalación Rápida

### 📥 Método 1: Desde Release (Recomendado)

<details>
<summary><b>🐧 Linux (Ubuntu/Debian)</b></summary>

```bash
# Descargar el paquete .deb desde Releases
wget https://github.com/Naoufal-Charafat/Trampas-y-Truenos/releases/latest/download/trampastruenos_1.1.0_amd64.deb

# Instalar (resuelve dependencias automáticamente)
sudo apt install ./trampastruenos_1.1.0_amd64.deb

# ¡Jugar!
trampastruenos
```

</details>

<details>
<summary><b>🪟 Windows</b></summary>

```powershell
# Descargar el instalador NSIS desde Releases
# Ejecutar TrampasTruenos-1.1.0-win64.exe
# Seguir el asistente de instalación
```

</details>

### 🔧 Método 2: Compilar desde Código Fuente

<details>
<summary><b>Con CMake (Recomendado - Multiplataforma)</b></summary>

```bash
# Clonar repositorio
git clone https://github.com/Naoufal-Charafat/Trampas-y-Truenos.git
cd Trampas-y-Truenos

# Configurar el proyecto con CMake
cmake -B build -S .

# Compilar el proyecto (incluye tests)
cmake --build build --parallel $(nproc)


```

</details>

<details>
<summary><b>Con Makefile (Linux)</b></summary>

```bash
# Compilación básica
make all

# Con ccache (más rápido)
make USE_CCACHE=1 -j8

# Ejecutar
make run
```

</details>

---

## 🏗️ Sistema de Construcción

### 📐 Entregable 1: Makefiles y ccache

El proyecto incluye un **Makefile profesional** con las siguientes características:

```makefile
# Comandos principales
make all              # Compilar proyecto
make clean            # Limpiar artefactos
make run              # Compilar y ejecutar
make install          # Instalar en sistema
make dist             # Generar paquete .deb

# Optimización con ccache
make USE_CCACHE=1 -j8 # Compilación paralela optimizada
make ccache-info      # Estadísticas de ccache
```

#### 📊 Resultados de Optimización

| Configuración | Tiempo | Mejora |
|:--------------|:------:|:------:|
| `make` (secuencial) | ~45s | - |
| `make -j4` | ~15s | 3x |
| `make -j8 USE_CCACHE=1` (2ª vez) | ~2s | **22x** |

> 📄 Documentación completa en [`doc/MAKEFILE_REPORT.md`](doc/MAKEFILE_REPORT.md)

---

### 🔄 Entregable 3: CMake Multiplataforma

El proyecto utiliza **CMake 3.14+** para compilación multiplataforma:

```cmake
# Características del CMakeLists.txt
- Detección automática de SO (Linux/Windows)
- Configuración de raylib vendorizada
- Generación de instaladores con CPack
  - Linux: .deb (Debian/Ubuntu)
  - Windows: NSIS installer
```

#### Compilación Multiplataforma

```bash
# Linux
cmake -B build && cmake --build build

# Windows (MinGW)
cmake -G "MinGW Makefiles" -B build && cmake --build build

# Generar instalador
cd build && cpack
```

---

## 📦 Sistema de Empaquetado

### 📐 Entregable 2: Empaquetado .deb

El proyecto sigue las **mejores prácticas de Debian** para empaquetado:

```
debian/
├── control          # Metadatos del paquete
├── rules            # Reglas de construcción
├── changelog        # Historial de versiones
├── copyright        # Licencias (MIT, zlib)
└── source/format    # Formato 3.0 (quilt)
```

#### 🔧 Estructura del Paquete Instalado

```
/usr/
├── games/
│   └── trampastruenos       # Ejecutable
├── share/
│   └── trampastruenos/
│       └── assets/          # Sprites y recursos
└── share/doc/
    └── trampastruenos/      # Documentación
```

#### ✅ Validaciones Implementadas

- ✅ Verificación con `lintian` (sin errores críticos)
- ✅ Checksums SHA256 y MD5 por paquete
- ✅ Adherencia a FHS (Filesystem Hierarchy Standard)
- ✅ Gestión automática de dependencias (`${shlibs:Depends}`)

> 📄 Documentación técnica completa en [`PACKAGING.md`](PACKAGING.md)

---

## 🤖 CI/CD con GitHub Actions

### Workflow de Release Automático

El proyecto incluye un workflow de GitHub Actions (`.github/workflows/release-packaging.yml`) que:

```yaml
Triggers:
  - Al crear un Release
  - Al pushear tags v*

Jobs:
  1. ⬇️ Checkout código
  2. 📦 Caché de ccache
  3. 🔧 Instalar dependencias
  4. 🏗️ Compilar con ccache
  5. 📦 Generar paquete .deb
  6. ✅ Validar con lintian
  7. ⬆️ Subir al Release
  8. 🔐 Generar checksums
```

#### 📊 Beneficios del CI/CD

| Característica | Beneficio |
|:---------------|:----------|
| **Compilación automática** | Cada release se compila en entorno limpio |
| **ccache en CI** | Builds incrementales ~80% más rápidos |
| **Validación lintian** | Garantiza calidad del paquete |
| **Checksums automáticos** | Verificación de integridad |
| **Artefactos de release** | Usuarios descargan .deb directamente |

---

## 📚 Entregables del Hito 2

<div align="center">

| # | Entregable | Estado | Documentación |
|:-:|:-----------|:------:|:-------------:|
| 1️⃣ | **Makefiles y ccache** | ✅ Completado | [`doc/MAKEFILE_REPORT.md`](doc/MAKEFILE_REPORT.md) |
| 2️⃣ | **Empaquetado .deb** | ✅ Completado | [`PACKAGING.md`](PACKAGING.md) |
| 3️⃣ | **CMake Multiplataforma** | ✅ Completado | [`CMakeLists.txt`](CMakeLists.txt) |

</div>

### 📋 Resumen de Issues Completadas (Hito 2)

<details>
<summary><b>Ver todas las issues completadas</b></summary>

#### 🎮 Gameplay
- ✅ #62 - Aplicar sprites del jugador
- ✅ #71 - Aplicar sprites a enemigos y background
- ✅ #66 - Aplicar sprites de power-ups
- ✅ #35 - Aplicar sprites de plataformas
- ✅ #58 - Plataformas compuestas (2-3 bloques)
- ✅ #56 - Lógica de generación de power-ups
- ✅ #57 - Power-up de score
- ✅ #39 - Power-up ganar vida
- ✅ #31 - Power-ups tiempo
- ✅ #32 - Power-up invencible
- ✅ #34 - Barra de vidas del jugador

#### 🖥️ UI/UX
- ✅ #37 - Mejorar pantallas de inicio
- ✅ #38 - Mejorar pantalla game over
- ✅ #36 - Diseños de sprites

#### 🛠️ Build System
- ✅ #42 - Crear Makefile básico funcional
- ✅ #43 - Soporte multi-directorio genérico
- ✅ #44 - Experimentar con compilación paralela
- ✅ #45 - Integrar ccache en Makefile
- ✅ #46 - Crear documentación MAKEFILE_REPORT.md

#### 📦 Empaquetado
- ✅ #50 - Elegir sistema de paquetes (.deb)
- ✅ #51 - Implementar reglas de empaquetado en Makefile
- ✅ #52 - Crear estructura debian/
- ✅ #53 - Generar y testear paquete instalable
- ✅ #54 - GitHub Action para empaquetado automático

#### 🔧 CMake
- ✅ #29 - Proyecto autoconfigurable multiplataforma (CMake + NSIS)

</details>

---

## 🌳 Estrategia Git Flow

```
        ╔═══════════════════════════════════╗
        ║      RAMA MAIN (PRODUCCIÓN)       ║
        ║   Código estable y verificado      ║
        ╚═══════════════════════════════════╝
                      ▲
                      │
        ╔═════════════╩════════════════╗
        ║   RAMA DEV (INTEGRACIÓN)     ║
        ║  Rama protegida, requiere PR │
        ╚═════════════╦════════════════╝
                      │
        ┌─────────────┴────────────────┐
        │                              │
        ▼                              ▼
    feature/*                    release/*
  (Nuevas features)        (Preparación versiones)
        │                              │
        └──────────────┬───────────────┘
                       ▼
              🔄 Pull Request
              ✅ Revisión requerida
              ✅ Merge a dev
```

**Ramas disponibles:**
- `main` → Producción (protegida)
- `dev` → Integración (protegida, rama default)
- `feature/*` → Desarrollo de nuevas características
- `release/*` → Preparación de versiones
- `hotfix/*` → Correcciones críticas urgentes

---

## 📦 Instalación desde Release

### 🎯 Método Recomendado: Paquete .deb

Para usuarios de **Ubuntu/Debian** y derivados, ofrecemos paquetes `.deb` generados automáticamente por **GitHub Actions** en cada release:

```bash
# 1. Descargar desde Releases
wget https://github.com/Naoufal-Charafat/Trampas-y-Truenos/releases/latest/download/trampastruenos_1.1.0_amd64.deb

# 2. Verificar integridad (opcional pero recomendado)
wget https://github.com/Naoufal-Charafat/Trampas-y-Truenos/releases/latest/download/trampastruenos_1.1.0_amd64.deb.sha256
sha256sum -c trampastruenos_1.1.0_amd64.deb.sha256

# 3. Instalar
sudo apt install ./trampastruenos_1.1.0_amd64.deb

# 4. ¡Jugar!
trampastruenos
```

### ✅ Ventajas del Paquete .deb

| Característica | Descripción |
|:---------------|:------------|
| 🤖 **Build automático** | Compilado en GitHub Actions con ccache |
| 📦 **Dependencias auto** | apt resuelve libX11, libGL, etc. |
| 🎮 **raylib incluido** | No requiere instalación separada |
| 🌍 **Global** | Ejecutable desde cualquier terminal |
| ✅ **Verificado** | Checksums SHA256/MD5 incluidos |
| 🧹 **Limpio** | Desinstalación con `apt remove` |

### 🔄 Actualizar / Desinstalar

```bash
# Actualizar
sudo apt install ./trampastruenos_NEW_VERSION.deb

# Desinstalar
sudo apt remove trampastruenos
```

> 📄 Para instrucciones detalladas: [`INSTALL.md`](INSTALL.md)

---

## 🎮 Cómo Jugar

### 🕹️ Controles

| Tecla | Acción |
|:-----:|:-------|
| **⬆️ / ESPACIO** | Saltar |
| **⬅️** | Mover izquierda |
| **➡️** | Mover derecha |
| **ESC** | Salir del juego |

### 🎯 Mecánicas

| Elemento | Descripción |
|:---------|:------------|
| 🟩 **Plataformas** | Salta entre ellas para avanzar |
| 👾 **Enemigos** | Evítalos o perderás vidas |
| ❤️ **ExtraLife** | +1 vida (máximo 5) |
| ⏱️ **TimeBonus** | +tiempo extra |
| 🛡️ **Shield** | Invencibilidad temporal |
| ⭐ **ScoreBonus** | Puntos extra |

---

## 🛠️ Desarrollo

### 📋 Requisitos para Desarrolladores

```bash
# Ubuntu/Debian
sudo apt-get install build-essential cmake ccache \
  libx11-dev libxrandr-dev libxi-dev libgl1-mesa-dev

# Herramientas de empaquetado (opcional)
sudo apt-get install debhelper devscripts lintian
```

### 🔧 Compilación

<details>
<summary><b>Con CMake (Multiplataforma)</b></summary>

```bash
mkdir build && cd build
cmake ..
cmake --build . -j$(nproc)
./TrampasTruenos
```

</details>

<details>
<summary><b>Con Makefile (Linux)</b></summary>

```bash
# Compilación estándar
make all

# Con optimización ccache
make USE_CCACHE=1 -j8

# Ejecutar
make run
```

</details>

### 📖 Convenciones de Código

| Tipo | Convención | Ejemplo |
|:-----|:-----------|:--------|
| Clases | `PascalCase` | `GameState`, `PowerUpSystem` |
| Métodos | `camelCase` | `handleInput()`, `update()` |
| Variables | `snake_case` | `delta_time`, `is_running` |
| Constantes | `UPPER_SNAKE_CASE` | `MAX_SPEED`, `SCREEN_WIDTH` |

---

## 📄 Documentación

| Documento | Descripción |
|:----------|:------------|
| [`INSTALL.md`](INSTALL.md) | Guía de instalación completa |
| [`PACKAGING.md`](PACKAGING.md) | Documentación técnica de empaquetado |
| [`doc/MAKEFILE_REPORT.md`](doc/MAKEFILE_REPORT.md) | Análisis de compilación paralela y ccache |
| [`doc/I18N_GUIDE.md`](doc/I18N_GUIDE.md) | Guía de Internacionalización y traducciones |
| [`doc/TESTING.md`](doc/TESTING.md) | Guía de testing |

---

## 🔗 Enlaces

| Recurso | Enlace |
|:--------|:-------|
| 📦 **Releases** | [GitHub Releases](https://github.com/Naoufal-Charafat/Trampas-y-Truenos/releases) |
| 🐛 **Issues** | [Reportar bugs](https://github.com/Naoufal-Charafat/Trampas-y-Truenos/issues) |
| 📚 **raylib** | [raylib.com](https://www.raylib.com/) |
| 🧩 **EnTT** | [github.com/skypjack/entt](https://github.com/skypjack/entt) |

---

## 📜 Licencia

Este proyecto está bajo la licencia **MIT**. Ver [LICENSE](LICENSE) para más detalles.

---

<div align="center">

### 🌟 ¡Gracias por jugar Trampas y Truenos! 🌟

**Hecho con ❤️ en C++17 + raylib + EnTT**

[![Star](https://img.shields.io/github/stars/Naoufal-Charafat/Trampas-y-Truenos?style=social)](https://github.com/Naoufal-Charafat/Trampas-y-Truenos)

[⬆️ Volver al inicio](#-trampas-y-truenos)

</div>
