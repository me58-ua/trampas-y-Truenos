# 🌍 Resumen Rápido: I18N/L10N en Trampas y Truenos

Se ha añadido soporte completo de **Internacionalización (I18N)** y **Localización (L10N)** al videojuego usando **GNU gettext**.

### Características

- **Español (es_ES)**: Idioma fuente (msgid)
- **Inglés (en_US)**: Traducción completa (10/10 mensajes)
- **Detección automática**: El juego usa el idioma del sistema
- **UTF-8**: Soporte completo de caracteres especiales (ñ, tildes)
- **Extensible**: Añadir nuevos idiomas es trivial

---

## 🚀 Instrucciones para el Usuario

### Como usuario de Trampas y Truenos

El juego detecta automáticamente tu idioma del sistema:

```bash
# El juego usará el idioma de tu sistema
./trampastruenos

# Forzar inglés
LANG=en_US.UTF-8 ./trampastruenos

# Forzar español
LANG=es_ES.UTF-8 ./trampastruenos
```

**No necesitas hacer nada más** - el juego se traducirá automáticamente.

---

## 👨‍💻 Instrucciones para Desarrolladores

### Añadir nuevos textos traducibles

```cpp
// 1. Incluir la cabecera
#include "i18n.hpp"

// 2. Envolver strings con _()
DrawText(_("Texto en español"), x, y, 20, WHITE);

// 3. Para formato con variables
char buffer[64];
snprintf(buffer, sizeof(buffer), _("Puntos: %d"), score);
```

### Actualizar traducciones

```bash
# Extraer nuevos textos
./Scripts/update_translations.sh extract

# Actualizar archivos .po
./Scripts/update_translations.sh update

# Editar traducciones manualmente
nano locale/en_US/LC_MESSAGES/trampastruenos.po

# Compilar
./Scripts/update_translations.sh compile

# Probar
LANG=en_US.UTF-8 ./build/TrampasTruenos
```

---

## 🌐 Instrucciones para Traductores

### Añadir un nuevo idioma (ejemplo: Francés)

```bash
# 1. Crear nueva traducción
./Scripts/update_translations.sh new fr_FR

# 2. Editar archivo de traducción
nano locale/fr_FR/LC_MESSAGES/trampastruenos.po

# Ejemplo de traducción:
#   msgid "Trampas y Truenos"
#   msgstr "Pièges et Tonnerre"
#
#   msgid "PAUSA"
#   msgstr "PAUSE"

# 3. Compilar
./Scripts/update_translations.sh compile

# 4. Probar
LANG=fr_FR.UTF-8 ./build/TrampasTruenos
```

---

## 📁 Archivos Importantes

### Archivos de Código

| Archivo | Descripción |
|:--------|:------------|
| [`src/i18n.hpp`](../src/i18n.hpp) | Macros de traducción (`_()`, `N_()`, `C_()`) |
| [`src/main.cpp`](../src/main.cpp) | Inicialización de gettext |
| [`CMakeLists.txt`](../CMakeLists.txt) | Configuración de I18N en CMake |

### Archivos de Traducción

| Archivo | Descripción |
|:--------|:------------|
| [`locale/trampastruenos.pot`](../locale/trampastruenos.pot) | Plantilla maestra extraída del código |
| [`locale/en_US/LC_MESSAGES/trampastruenos.po`](../locale/en_US/LC_MESSAGES/trampastruenos.po) | Traducción al inglés |
| `locale/en_US/LC_MESSAGES/trampastruenos.mo` | Binario compilado (generado automáticamente) |

### Scripts  

| Archivo | Descripción |
|:--------|:------------|
| [`Scripts/update_translations.sh`](../Scripts/update_translations.sh) | Script de automatización |
 

 
---

## ❓ FAQ

### ¿Por qué no veo las traducciones?

**Respuesta**: Asegúrate de que:
1. gettext esté instalado: `sudo apt-get install gettext`
2. El proyecto se compiló con I18N habilitado (CMake debe decir "Libintl encontrado")
3. Los archivos .mo están compilados: `./Scripts/update_translations.sh compile`
4. Estás ejecutando desde el directorio correcto (debe encontrar `locale/`)


### ¿Cómo cambio el idioma?

**Respuesta**: Usa la variable de entorno `LANG`:
```bash
LANG=en_US.UTF-8 ./trampastruenos
```
  

### Para Traductores
- 🇫🇷 Francés (fr_FR)
- 🇩🇪 Alemán (de_DE)
- 🇵🇹 Portugués (pt_BR)
- 🇮🇹 Italiano (it_IT)
- 🇷🇺 Ruso (ru_RU)

--- 