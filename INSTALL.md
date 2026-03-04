# 📦 Guía de Instalación — Trampas y Truenos

Esta guía proporciona instrucciones detalladas para instalar **Trampas y Truenos** en sistemas Linux basados en Debian/Ubuntu mediante el paquete `.deb`.

---

## 📋 Requisitos del Sistema

### Sistema Operativo

El paquete `.deb` es compatible con:

| Distribución | Versión Mínima | Estado |
|-------------|----------------|--------|
| **Ubuntu** | 20.04 LTS (Focal) | ✅ Recomendado |
| **Ubuntu** | 22.04 LTS (Jammy) | ✅ Recomendado |
| **Ubuntu** | 24.04 LTS (Noble) | ✅ Recomendado |
| **Debian** | 11 (Bullseye) | ✅ Soportado |
| **Debian** | 12 (Bookworm) | ✅ Soportado |
| **Linux Mint** | 20+ | ✅ Soportado |
| **Pop!_OS** | 20.04+ | ✅ Soportado |

### Dependencias del Sistema

El paquete `.deb` **instala automáticamente** las siguientes dependencias:

- **libx11-6** - Sistema de ventanas X11
- **libxrandr2** - Extensión RandR para resolución de pantalla
- **libxinerama1** - Soporte multi-monitor
- **libxcursor1** - Cursores del sistema
- **libxi6** - Input devices
- **libgl1** - OpenGL
- **libc6** (>= 2.31) - Biblioteca estándar C
- **libstdc++6** (>= 11) - Biblioteca estándar C++

> **ℹ️ Nota Técnica**: raylib está **empaquetado con el juego** (vendored), por lo que no necesitas instalarla por separado.

---

## 🚀 Instalación Paso a Paso

### Método 1: Instalación desde .deb (Recomendado)

#### 1️⃣ Descargar el Paquete

**Opción A: Desde GitHub Releases**

```bash
# Navegar al directorio de descargas
cd ~/Downloads

# Descargar la última versión (reemplaza X.X.X con la versión actual)
wget https://github.com/Naoufal-Charafat/Trampas-y-Truenos/releases/download/vX.X.X/trampastruenos_X.X.X_amd64.deb
```

**Opción B: Desde el navegador**

1. Visita https://github.com/Naoufal-Charafat/Trampas-y-Truenos/releases
2. Descarga el archivo `trampastruenos_X.X.X_amd64.deb`
3. El archivo se guardará en `~/Downloads/`

#### 2️⃣ Instalar el Paquete

```bash
# Navegar al directorio donde descargaste el .deb
cd ~/Downloads

# Instalar con apt (resuelve dependencias automáticamente)
sudo apt install ./trampastruenos_*.deb
```

**¿Qué hace este comando?**
- ✅ Verifica integridad del paquete
- ✅ Instala dependencias faltantes automáticamente
- ✅ Copia archivos a sus ubicaciones del sistema
- ✅ Registra el paquete en la base de datos dpkg
- ✅ Configura el ejecutable en `/usr/bin/`

#### 3️⃣ Verificar Instalación

```bash
# Verificar que el paquete está instalado
dpkg -l | grep trampastruenos

# Ver todos los archivos instalados
dpkg -L trampastruenos

# Ver información del paquete
apt show trampastruenos
```

**Salida esperada:**

```
Package: trampastruenos
Version: X.X.X
Status: install ok installed
Description: Trampas y Truenos - Videojuego 2D de plataformas
```

#### 4️⃣ Ejecutar el Juego

```bash
# Desde cualquier directorio
trampastruenos

# O desde el menú de aplicaciones (si tu entorno de escritorio lo soporta)
# Busca "Trampas y Truenos" en el lanzador de aplicaciones
```

---

### Método 2: Compilación desde Código Fuente

Si prefieres compilar desde el código fuente, consulta la sección [🚀 Compilación y Ejecución](README.md#-compilación-y-ejecución) del README principal.

---

## 🔧 Resolución de Problemas

### ❌ Error: "dpkg: error processing package"

**Problema:** dpkg no puede instalar por conflictos de dependencias.

**Solución:**

```bash
# Corregir dependencias rotas
sudo apt --fix-broken install

# Intentar instalar de nuevo
sudo apt install ./trampastruenos_*.deb
```

### ❌ Error: "Package architecture (amd64) does not match system"

**Problema:** Estás intentando instalar en un sistema de 32 bits o ARM.

**Solución:**
- El paquete actual solo soporta **amd64** (x86_64)
- Para ARM64 o ARM, debes compilar desde fuente

### ❌ Error: "Failed to execute trampastruenos"

**Problema:** Falta alguna biblioteca del sistema.

**Solución:**

```bash
# Verificar dependencias faltantes
ldd /usr/bin/trampastruenos

# Instalar dependencias de raylib manualmente
sudo apt-get install libx11-6 libxrandr2 libxinerama1 libxcursor1 libxi6 libgl1

# Reinstalar el paquete
sudo apt install --reinstall ./trampastruenos_*.deb
```

### ❌ Error: "Permission denied"

**Problema:** No tienes permisos para instalar paquetes.

**Solución:**

```bash
# Asegúrate de usar sudo
sudo apt install ./trampastruenos_*.deb

# Verificar que tu usuario está en el grupo sudo
groups | grep sudo
```

### 🐛 El Juego se Cierra Inmediatamente

**Diagnóstico:**

```bash
# Ejecutar en modo verbose para ver errores
trampastruenos --verbose

# Ver logs del sistema
journalctl -xe | grep trampastruenos
```

**Soluciones comunes:**
- Verifica que tienes drivers gráficos actualizados (OpenGL 2.1+)
- Asegúrate de que no hay otra instancia corriendo: `pkill trampastruenos`
- Ejecuta desde terminal para ver mensajes de error

### 🖥️ Problemas con Pantallas Multi-Monitor

**Problema:** El juego no detecta la pantalla correcta.

**Solución:**

```bash
# Listar monitores disponibles
xrandr --listmonitors

# Configurar monitor principal
xrandr --output <NOMBRE_MONITOR> --primary
```

---

## 🗑️ Desinstalación

### Desinstalar Completamente

```bash
# Desinstalar el paquete
sudo apt remove trampastruenos

# Desinstalar y eliminar archivos de configuración
sudo apt purge trampastruenos

# Limpiar dependencias huérfanas
sudo apt autoremove
```

### Verificar Desinstalación

```bash
# Verificar que el paquete fue removido
dpkg -l | grep trampastruenos

# No debería mostrar nada, o mostrar "rc" (removed, config files remain)
```

---

## 📍 Ubicaciones de Archivos del Sistema

Después de la instalación, los archivos se encuentran en:

| Archivo | Ubicación | Propósito |
|---------|-----------|-----------|
| **Ejecutable** | `/usr/bin/trampastruenos` | Binario principal del juego |
| **Assets (Sprites)** | `/usr/share/trampastruenos/assets/` | Recursos gráficos |
| **Documentación** | `/usr/share/doc/trampastruenos/` | README, changelog, copyright |
| **Icono** | `/usr/share/pixmaps/trampastruenos.png` | Icono de la aplicación |
| **Desktop Entry** | `/usr/share/applications/trampastruenos.desktop` | Entrada del menú |

Puedes verificar todas las ubicaciones con:

```bash
dpkg -L trampastruenos
```

---

## 🔐 Verificación de Integridad del Paquete

### Verificar Checksums (MD5)

```bash
# Ver checksums de archivos instalados
sudo debsums trampastruenos
```

**Salida esperada:**
```
/usr/bin/trampastruenos                                                      OK
/usr/share/trampastruenos/assets/sprites/player.png                          OK
...
```

### Verificar Firma del Paquete (Futuro)

> **ℹ️ Nota**: En futuras versiones, los paquetes estarán firmados con GPG para mayor seguridad.

---

## 📊 Información del Sistema del Paquete

### Metadatos del Paquete .deb

El paquete incluye la siguiente información:

```
Package: trampastruenos
Version: X.X.X
Section: games
Priority: optional
Architecture: amd64
Depends: libc6 (>= 2.31), libstdc++6 (>= 11), libx11-6, libxrandr2, libxinerama1, libxcursor1, libxi6, libgl1
Maintainer: Naoufal Charafat <nc25@alu.ua.es>
Homepage: https://github.com/Naoufal-Charafat/Trampas-y-Truenos
Description: Trampas y Truenos - Videojuego 2D de plataformas
 Un videojuego 2D de plataformas desarrollado en C++17 con raylib.
 Incluye generación procedural de bloques, sistema de estados finitos,
 y mecánicas de juego desafiantes.
```

### Estructura Interna del .deb

```
trampastruenos_X.X.X_amd64.deb
├── control.tar.gz
│   ├── control         (Metadatos del paquete)
│   ├── md5sums         (Checksums de archivos)
│   └── copyright       (Licencia MIT)
├── data.tar.xz
│   ├── usr/
│   │   ├── bin/
│   │   │   └── trampastruenos (ejecutable)
│   │   └── share/
│   │       ├── trampastruenos/ (assets)
│   │       ├── doc/trampastruenos/ (docs)
│   │       └── applications/ (desktop entry)
└── debian-binary       (Versión del formato .deb)
```

---

## 🌍 Dependencias Vendored (Incluidas)

**raylib** está **empaquetada junto con el juego** (vendored), por lo que:

✅ **No necesitas instalar raylib por separado**  
✅ **El juego funciona out-of-the-box**  
✅ **No hay conflictos con otras versiones de raylib**  

**Razón técnica:**
- `libraylib-dev` no está disponible en los repositorios oficiales de Ubuntu/Debian
- Incluir raylib en el paquete garantiza compatibilidad y evita problemas de dependencias

---

## 🆘 Soporte y Ayuda

### Reportar Problemas de Instalación

Si encuentras problemas durante la instalación:

1. **Abre un issue** en GitHub: https://github.com/Naoufal-Charafat/Trampas-y-Truenos/issues
2. **Incluye la siguiente información:**
   ```bash
   # Versión del SO
   lsb_release -a
   
   # Arquitectura del sistema
   uname -m
   
   # Versión del paquete instalado
   dpkg -l | grep trampastruenos
   
   # Log de errores
   sudo apt install ./trampastruenos_*.deb 2>&1 | tee install-log.txt
   ```

3. **Adjunta el archivo `install-log.txt`** al issue

### Documentación Adicional

- **README.md**: Información general del proyecto
- **PACKAGING.md**: Detalles técnicos del empaquetado
- **CONTRIBUTING.md**: Guía para contribuidores

---

## 🎮 ¡A Jugar!

Una vez instalado, simplemente ejecuta:

```bash
trampastruenos
```

**Controles básicos:**
- **ESPACIO / ↑**: Saltar
- **← / →**: Mover izquierda/derecha
- **ESC**: Salir

---

<div align="center">

### 🌟 ¡Disfruta de Trampas y Truenos! 🌟

**Hecho con ❤️ en C++17 + raylib**

[🔙 Volver al README principal](README.md)

</div>
