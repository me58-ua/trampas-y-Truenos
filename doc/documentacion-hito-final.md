# Entregable 3: Requisitos Cumplidos

## 1. Distribuibles del Juego Multiplataforma

### Linux (Debian/Ubuntu)
- **Formato**: Paquete `.deb` generado automáticamente
- **Herramienta**: CPack con generador DEB
- **Instalación**:
  ```bash
  sudo dpkg -i trampastruenos_1.2.0_amd64.deb
  ```
- **Automatización**: El workflow `release-packaging.yml` genera el paquete en cada release

### Windows
- **Formato**: Instalador NSIS `.exe`
- **Herramienta**: CPack con generador NSIS
- **Configuración CMake**:
  ```cmake
  set(CPACK_GENERATOR "NSIS")
  set(CPACK_NSIS_DISPLAY_NAME "Trampas y Truenos")
  ```

### Web (Bonus)
- **Formato**: WebAssembly (HTML5)
- **Herramienta**: Emscripten
- **Publicación**: Jugable directamente en navegador

---

## 2. Suite de Tests

### Framework Utilizado
- **Boost.Test** integrado con **CTest**
- **Total**: 48 tests distribuidos en 4 suites

### Suites de Tests

| Suite | Nº Tests | Descripción |
|-------|----------|-------------|
| `test_powerups` | 13 | Sistema de power-ups (TimeBonus, ExtraLife, Shield, ScoreMultiplier) |
| `test_character` | 6 | Físicas del jugador (salto, gravedad, colisiones) |
| `test_traps` | 14 | Trampas (Spikes y Enemigos) |
| `test_platform_blocks` | 15 | Bloques de plataforma y scroll |

### Integración CI/CD
- **Workflow**: `.github/workflows/tests.yml`
- **Plataformas**: Windows (MinGW) y Linux
- **Ejecución**: En cada push y pull request
- **Comando**: `ctest --output-on-failure`

### Estrategia de Ramas
- Los tests se ejecutan en **todas las ramas** (`feature/*`, `dev`, `main`)
- El merge a `dev` requiere que todos los tests pasen
- Las releases se crean únicamente desde `main` después de validación completa

---

## 3. Localización (I18N)

### Idiomas Soportados
- 🇪🇸 **Español** (por defecto)
- 🇬🇧 **Inglés**

### Herramienta
- **GNU gettext**
- Archivos `.po` y `.mo` en `locale/`

### Estructura
```
locale/
├── es/LC_MESSAGES/
│   └── trampastruenos.po
├── en/LC_MESSAGES/
│   └── trampastruenos.po
└── trampastruenos.pot (plantilla)
```

### Implementación
- Macros `_("texto")` para textos traducibles
- Detección automática del idioma del sistema
- Compilación de traducciones integrada en CMake

### Textos Localizados
- Título del juego
- Menús (Iniciar, Salir)
- Mensajes de UI (Game Over, Puntuación, Vidas)
- Instrucciones

---

## 4. Publicación en Itch.io

### Página del Juego
- **URL**: [https://juankodev.itch.io/trampas-y-truenos](https://juankodev.itch.io/trampas-y-truenos)

### Contenido de la Página
- ✅ Descripción detallada del juego
- ✅ Capturas de pantalla
- ✅ Instrucciones de juego
- ✅ Créditos

### Descargas Disponibles
| Plataforma | Formato | Archivo |
|------------|---------|---------|
| Linux (Debian/Ubuntu) | `.deb` | `trampastruenos-v1.2.0-amd64.deb` |
| Windows | `.exe` (Instalador NSIS) | `TrampasTruenos-1.2.0-win64.exe` |
| Web | HTML5 | Jugable en navegador |

### Personalización
- Página decorada con la estética del juego
- Banner y thumbnails personalizados
- Tags relevantes para descubrimiento

---

## Resumen de Cumplimiento

| Requisito | Estado | Evidencia |
|-----------|--------|-----------|
| Distribuible Linux (.deb) | ✅ | `release-packaging.yml`, CPack DEB |
| Distribuible Windows | ✅ | CPack NSIS |
| Suite de tests (≥10) | ✅ | 48 tests en 4 suites |
| Tests con CTest | ✅ | `tests/CMakeLists.txt` |
| Tests en CI | ✅ | `.github/workflows/tests.yml` |
| Localización (2 idiomas) | ✅ | Español + Inglés con gettext |
| Publicación Itch.io | ✅ | Página personalizada con descargas |
