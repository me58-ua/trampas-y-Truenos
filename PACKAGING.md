# 📦 Documentación Técnica de Empaquetado

Este documento detalla las **decisiones técnicas**, **arquitectura de empaquetado** y **flujo de trabajo** para la creación del paquete `.deb` de **Trampas y Truenos**.

---

## 🎯 Objetivo del Documento

Proporcionar una guía técnica completa para:
- 🏗️ Entender la arquitectura del sistema de empaquetado `.deb`
- 📋 Documentar decisiones técnicas y justificaciones
- 🔄 Facilitar el mantenimiento y actualización del paquete
- 🤝 Servir como referencia para futuros contribuidores

---

## 🤔 Decisión: ¿Por qué .deb?

### Contexto del Proyecto

**Trampas y Truenos** es un videojuego 2D desarrollado en C++17 con raylib, diseñado para sistemas Linux basados en Debian/Ubuntu.

### Alternativas Evaluadas

| Formato | Ventajas | Desventajas | Decisión |
|---------|----------|-------------|----------|
| **`.deb`** | ✅ Nativo en Debian/Ubuntu<br>✅ Integración total con el sistema<br>✅ Gestión automática de dependencias<br>✅ Amplia adopción | ❌ Requiere compilación por arquitectura<br>❌ Proceso de creación más complejo | ✅ **ELEGIDO** |
| **Flatpak** | ✅ Sandboxing<br>✅ Universal en Linux<br>✅ Actualizaciones fáciles | ❌ Mayor tamaño del paquete<br>❌ Overhead de runtime<br>❌ Menor integración con el sistema | ❌ Rechazado |
| **AppImage** | ✅ Portable<br>✅ No requiere instalación | ❌ No se integra con el sistema<br>❌ Sin gestión de dependencias<br>❌ Actualizaciones manuales | ❌ Rechazado |
| **Snap** | ✅ Sandboxing<br>✅ Actualizaciones automáticas | ❌ Startup lento<br>❌ Controversial en la comunidad<br>❌ Menor control del desarrollador | ❌ Rechazado |

### Justificación de la Decisión: `.deb`

**Razones principales:**

1. **🎯 Público objetivo**: Usuarios de Ubuntu/Debian que esperan paquetes `.deb` nativos
2. **⚙️ Integración del sistema**: Integración completa con `apt`, menús de aplicaciones, y políticas del sistema
3. **📦 Gestión de dependencias**: `apt` resuelve automáticamente todas las dependencias (`libx11-6`, `libgl1`, etc.)
4. **🔐 Confianza del usuario**: Los paquetes `.deb` son el estándar de facto en el ecosistema Debian
5. **📊 Simplicidad arquitectónica**: Para un juego nativo C++, `.deb` es la opción más directa

**Referencia inspiradora:**
- El proyecto **[broken-bird](https://github.com/antoniorv6/broken-bird)** de [@antoniorv6](https://github.com/antoniorv6) sigue un patrón similar: videojuego C++ + raylib empaquetado como `.deb`
- Este proyecto valida nuestro enfoque y sirve como referencia arquitectónica

---

## 🏗️ Arquitectura del Sistema de Empaquetado

### Flujo Completo del Proceso

```
┌─────────────────────────────────────────────────────────────┐
│                    CÓDIGO FUENTE (src/)                      │
│         C++17 + raylib + Sistemas ECS + Estados              │
└────────────────────┬────────────────────────────────────────┘
                     │
                     ▼
┌─────────────────────────────────────────────────────────────┐
│                  COMPILACIÓN (Makefile)                      │
│  • g++ -std=c++17 -Wall -Wextra -O2                          │
│  • Vendor: raylib headers (vendor/include/)                  │
│  • Output: binario trampastruenos                            │
└────────────────────┬────────────────────────────────────────┘
                     │
                     ▼
┌─────────────────────────────────────────────────────────────┐
│            STAGING (DESTDIR=/tmp/staging)                    │
│  • make install DESTDIR=/tmp/staging PREFIX=/usr             │
│  • FHS: /usr/bin/, /usr/share/, /usr/share/doc/              │
│  • Staging NO contamina el sistema host                      │
└────────────────────┬────────────────────────────────────────┘
                     │
                     ▼
┌─────────────────────────────────────────────────────────────┐
│          DEBIAN METADATA (debian/ directory)                 │
│  • debian/control     (dependencias, descripción)            │
│  • debian/rules       (script de construcción)               │
│  • debian/changelog   (historial de versiones)               │
│  • debian/copyright   (licencia MIT)                         │
│  • debian/install     (mapeo de archivos)                    │
└────────────────────┬────────────────────────────────────────┘
                     │
                     ▼
┌─────────────────────────────────────────────────────────────┐
│       CONSTRUCCIÓN DEL .deb (debuild / dpkg-deb)             │
│  • debhelper ejecuta debian/rules                            │
│  • Empaqueta: control.tar.gz + data.tar.xz                   │
│  • Output: trampastruenos_X.X.X_amd64.deb                    │
└────────────────────┬────────────────────────────────────────┘
                     │
                     ▼
┌─────────────────────────────────────────────────────────────┐
│         VALIDACIÓN (lintian + dpkg + tests)                  │
│  • lintian: warnings y errores de políticas Debian           │
│  • dpkg -c: listar contenido del paquete                     │
│  • dpkg -I: inspeccionar metadata                            │
│  • Test de instalación en entorno limpio                     │
└────────────────────┬────────────────────────────────────────┘
                     │
                     ▼
┌─────────────────────────────────────────────────────────────┐
│          PUBLICACIÓN (GitHub Releases)                       │
│  • Upload del .deb como release asset                        │
│  • Changelog y notas de versión                              │
│  • SHA256 checksums para verificación                        │
└─────────────────────────────────────────────────────────────┘
```

---

## 📁 Estructura del Directorio `debian/`

### Archivos Esenciales

El directorio `debian/` contiene todos los metadatos necesarios para construir el paquete:

```
debian/
├── changelog           # Historial de versiones (dch mantiene formato)
├── control             # Metadatos: dependencias, descripción, maintainer
├── copyright           # Licencia MIT y copyright
├── rules               # Script de construcción (Makefile wrapper)
├── install             # Mapeo de archivos a instalar
├── compat              # Nivel de compatibilidad debhelper (13)
└── source/
    └── format          # Formato del paquete fuente (3.0 quilt)
```

### Archivo Crítico: `debian/control`

Este archivo define la **identidad y dependencias** del paquete:

```control
Source: trampastruenos
Section: games
Priority: optional
Maintainer: Naoufal Charafat <nc25@alu.ua.es>
Build-Depends: debhelper-compat (= 13),
               g++ (>= 4:7),
               make
Standards-Version: 4.6.2
Homepage: https://github.com/Naoufal-Charafat/Trampas-y-Truenos
Vcs-Git: https://github.com/Naoufal-Charafat/Trampas-y-Truenos.git
Vcs-Browser: https://github.com/Naoufal-Charafat/Trampas-y-Truenos

Package: trampastruenos
Architecture: amd64
Depends: ${shlibs:Depends}, ${misc:Depends}
Description: Trampas y Truenos - Videojuego 2D de plataformas
 Un videojuego 2D de plataformas desarrollado en C++17 con raylib.
 Incluye generación procedural de bloques, sistema de estados finitos,
 y mecánicas de juego desafiantes.
 .
 Características principales:
  - Generación procedural de niveles
  - Sistema de estados finitos (FSM)
  - Física y colisiones realistas
  - Gráficos 2D con raylib
```

**Campos importantes:**

| Campo | Descripción | Valor |
|-------|-------------|-------|
| `Section` | Categoría del paquete | `games` (apropiado para videojuegos) |
| `Priority` | Importancia del paquete | `optional` (no es crítico para el sistema) |
| `Build-Depends` | Herramientas necesarias para compilar | `debhelper-compat (= 13), g++ (>= 4:7), make` |
| `Depends` | Dependencias en runtime | `${shlibs:Depends}` (auto-detectadas), `${misc:Depends}` |
| `Architecture` | Arquitecturas soportadas | `amd64` (x86_64) |

**⚠️ Nota Importante sobre `${shlibs:Depends}`:**

```bash
# Debhelper AUTOMÁTICAMENTE detecta dependencias de librerías compartidas:
# dpkg-shlibdeps analiza el binario y genera:
# ${shlibs:Depends} = libc6 (>= 2.31), libstdc++6 (>= 11), libx11-6, libxrandr2, ...
```

Esto elimina la necesidad de especificar manualmente cada biblioteca del sistema.

### Archivo Crítico: `debian/rules`

Este es el **script de construcción** que ejecuta debhelper:

```makefile
#!/usr/bin/make -f
# debian/rules para trampastruenos

%:
	dh $@

override_dh_auto_install:
	$(MAKE) install DESTDIR=$(CURDIR)/debian/trampastruenos PREFIX=/usr

override_dh_auto_test:
	# Desactivar tests automáticos (juego gráfico no puede testear en headless)
	@echo "Skipping tests: graphical game requires display"
```

**¿Qué hace cada parte?**

| Directiva | Función |
|-----------|---------|
| `dh $@` | Ejecuta la secuencia completa de debhelper (configurar, compilar, instalar, empaquetar) |
| `override_dh_auto_install` | Sobrescribe la fase de instalación para usar nuestro `make install` con `DESTDIR` |
| `override_dh_auto_test` | Deshabilita tests automáticos (juegos gráficos requieren display) |

### Archivo Crítico: `debian/changelog`

Mantiene el historial de versiones en formato **Debian Policy**:

```
trampastruenos (1.0.0-1) noble; urgency=medium

  * Initial release
  * Empaquetado para Ubuntu 24.04 (Noble)
  * Sistema de estados finitos implementado
  * Generación procedural de bloques funcional

 -- Naoufal Charafat <nc25@alu.ua.es>  Mon, 13 Jan 2025 10:00:00 +0100
```

**Formato estricto:**
```
package (version-revision) distribution; urgency=level

  * Change 1
  * Change 2

 -- Maintainer Name <email>  Date in RFC 2822 format
```

**Generar nueva entrada:**
```bash
dch -i  # Incrementa versión y abre editor
dch -v 1.1.0-1  # Especificar versión manualmente
```

---

## 🔧 Conceptos Técnicos Fundamentales

### 1. `DESTDIR`: Staging Directory

**Problema que resuelve:**
- Durante `make install`, no queremos instalar directamente en `/usr/bin/` del sistema host
- Necesitamos un **área de staging** temporal donde preparar los archivos

**Solución:**

```makefile
# En el Makefile:
install:
	install -D -m 0755 trampastruenos $(DESTDIR)$(PREFIX)/bin/trampastruenos
	install -D -m 0644 assets/sprites/* $(DESTDIR)$(PREFIX)/share/trampastruenos/assets/sprites/
	install -D -m 0644 README.md $(DESTDIR)$(PREFIX)/share/doc/trampastruenos/README.md
```

**Ejemplo de uso:**

```bash
# make install SIN DESTDIR (PELIGROSO, contamina el sistema):
make install PREFIX=/usr
# Esto instalaría DIRECTAMENTE en /usr/bin/trampastruenos del sistema host

# make install CON DESTDIR (CORRECTO, staging):
make install DESTDIR=/tmp/staging PREFIX=/usr
# Esto instala en /tmp/staging/usr/bin/trampastruenos (aislado)
```

**Flujo en debian/rules:**

```makefile
override_dh_auto_install:
	$(MAKE) install DESTDIR=$(CURDIR)/debian/trampastruenos PREFIX=/usr
	# Aquí, DESTDIR = /ruta/completa/al/build/debian/trampastruenos/
	# Los archivos van a: debian/trampastruenos/usr/bin/trampastruenos
	# dpkg-deb luego empaqueta ese directorio como si fuera la raíz /
```

### 2. FHS: Filesystem Hierarchy Standard

El **FHS** define dónde van los archivos en sistemas Linux:

| Tipo de Archivo | Ubicación FHS | Ejemplo |
|----------------|---------------|---------|
| **Ejecutables del usuario** | `/usr/bin/` | `/usr/bin/trampastruenos` |
| **Assets / Data de aplicaciones** | `/usr/share/<app>/` | `/usr/share/trampastruenos/assets/` |
| **Documentación** | `/usr/share/doc/<app>/` | `/usr/share/doc/trampastruenos/README.md` |
| **Iconos de aplicaciones** | `/usr/share/pixmaps/` | `/usr/share/pixmaps/trampastruenos.png` |
| **Desktop entries** | `/usr/share/applications/` | `/usr/share/applications/trampastruenos.desktop` |
| **Man pages** | `/usr/share/man/man1/` | `/usr/share/man/man1/trampastruenos.1.gz` |

**⚠️ Ubicaciones PROHIBIDAS para paquetes:**
- ❌ `/usr/local/` - Reservado para instalaciones manuales del administrador
- ❌ `/opt/` - Solo para software propietario o de terceros
- ❌ `/home/` - Archivos del usuario, NO del sistema

### 3. `debhelper`: Automatización del Proceso

**debhelper** es una suite de herramientas que automatizan tareas repetitivas:

| Herramienta | Función |
|------------|---------|
| `dh_auto_configure` | Detecta y ejecuta `./configure` si existe |
| `dh_auto_build` | Detecta y ejecuta `make` |
| `dh_auto_install` | Ejecuta `make install` con `DESTDIR` |
| `dh_shlibdeps` | Detecta dependencias de librerías compartidas (genera `${shlibs:Depends}`) |
| `dh_strip` | Elimina símbolos de debug para reducir tamaño |
| `dh_compress` | Comprime documentación |
| `dh_fixperms` | Corrige permisos de archivos |
| `dh_installdeb` | Copia scripts de mantenimiento (postinst, prerm, etc.) |
| `dh_gencontrol` | Genera el archivo `control` final del paquete |
| `dh_builddeb` | Construye el `.deb` final |

**Secuencia completa de `dh`:**

```bash
dh binary
# Ejecuta en orden:
dh_testroot
dh_prep
dh_auto_configure
dh_auto_build
dh_auto_test
dh_auto_install
dh_install
dh_installdocs
dh_installchangelogs
dh_compress
dh_fixperms
dh_strip
dh_shlibdeps  # <-- Aquí se detectan ${shlibs:Depends}
dh_gencontrol
dh_builddeb
```

### 4. Dependencias Vendored: `raylib`

**Problema:**
- `libraylib-dev` **NO está disponible** en los repositorios oficiales de Ubuntu/Debian
- Usuarios tendrían que compilar raylib manualmente (mal UX)

**Solución: Vendoring**

```
vendor/
├── include/
│   ├── raylib.h
│   ├── raymath.h
│   └── rlgl.h
└── lib/
    └── libraylib.a  (biblioteca estática)
```

**Compilación:**

```bash
# Enlazamos estáticamente raylib:
g++ -std=c++17 -o trampastruenos src/*.cpp \
    -I vendor/include/ \
    -L vendor/lib/ -lraylib -static-libstdc++ \
    -lGL -lm -lpthread -ldl -lrt -lX11
```

**Consecuencias:**
- ✅ El binario final **incluye raylib dentro**
- ✅ No necesitamos `libraylib-dev` en `Build-Depends`
- ✅ No necesitamos `libraylib5` en `Depends` (runtime)
- ✅ Usuarios instalan y ejecutan sin dependencias externas de raylib

**En `debian/control`:**

```control
Build-Depends: debhelper-compat (= 13),
               g++ (>= 4:7),
               make
# NO incluimos libraylib-dev porque está vendored
```

---

## 🛠️ Herramientas del Ecosistema Debian

### Herramientas de Construcción

| Herramienta | Función | Cuándo Usarla |
|------------|---------|---------------|
| `dh_make` | Inicializa el directorio `debian/` con plantillas | Primera vez creando el paquete |
| `debuild` | Construye el paquete y ejecuta lintian | Construcción local completa |
| `dpkg-buildpackage` | Constructor de bajo nivel | Construcción sin validaciones extras |
| `debhelper` | Suite de scripts de automatización | Siempre (integrado en `debian/rules`) |

### Herramientas de Validación

| Herramienta | Función | Output |
|------------|---------|--------|
| `lintian` | Valida políticas Debian | Errores (E:), Warnings (W:), Info (I:) |
| `dpkg -c <.deb>` | Lista contenido del paquete | Árbol de archivos |
| `dpkg -I <.deb>` | Inspecciona metadata | Campos de `control` |
| `dpkg -i <.deb>` | Instala el paquete localmente | Test de instalación |
| `debsums` | Verifica checksums MD5 de archivos instalados | Integridad post-instalación |

### Comandos Comunes

```bash
# Inicializar debian/ (solo primera vez)
dh_make --native --single --packagename trampastruenos_1.0.0

# Construir el paquete
debuild -us -uc  # Sin firmar (para desarrollo)
debuild -sa      # Con firma (para producción)

# Validar con lintian
lintian trampastruenos_1.0.0-1_amd64.deb

# Inspeccionar el .deb
dpkg -c trampastruenos_1.0.0-1_amd64.deb  # Listar archivos
dpkg -I trampastruenos_1.0.0-1_amd64.deb  # Ver metadata

# Instalar localmente para testing
sudo dpkg -i trampastruenos_1.0.0-1_amd64.deb
sudo apt install -f  # Resolver dependencias faltantes

# Verificar instalación
dpkg -L trampastruenos  # Ver archivos instalados
apt show trampastruenos  # Ver info del paquete
debsums trampastruenos  # Verificar integridad
```

---

## 📊 Anatomía de un .deb

### Estructura Interna

Un archivo `.deb` es un archivo **ar** que contiene 3 componentes:

```bash
$ ar t trampastruenos_1.0.0-1_amd64.deb
debian-binary
control.tar.gz
data.tar.xz
```

**Inspección completa:**

```bash
# Extraer el .deb manualmente
mkdir deb-extract
cd deb-extract
ar x ../trampastruenos_1.0.0-1_amd64.deb

# Ver contenido de control.tar.gz
tar -xzf control.tar.gz
cat control  # Metadatos del paquete
cat md5sums  # Checksums de archivos

# Ver contenido de data.tar.xz
tar -xJf data.tar.xz
ls -lR usr/  # Árbol de archivos a instalar
```

### Archivo: `debian-binary`

```
2.0
```

Indica la versión del formato `.deb` (actualmente 2.0).

### Archivo: `control.tar.gz`

Contiene los metadatos del paquete:

```
control           # Información del paquete
md5sums           # Checksums MD5 de todos los archivos
conffiles         # Archivos de configuración a preservar
postinst          # Script ejecutado tras instalación
prerm             # Script ejecutado antes de desinstalación
postrm            # Script ejecutado tras desinstalación
```

**Ejemplo de `control`:**

```
Package: trampastruenos
Version: 1.0.0-1
Architecture: amd64
Maintainer: Naoufal Charafat <nc25@alu.ua.es>
Installed-Size: 5120
Depends: libc6 (>= 2.31), libstdc++6 (>= 11), libx11-6, libxrandr2, libxinerama1, libxcursor1, libxi6, libgl1
Section: games
Priority: optional
Homepage: https://github.com/Naoufal-Charafat/Trampas-y-Truenos
Description: Trampas y Truenos - Videojuego 2D de plataformas
 Un videojuego 2D de plataformas desarrollado en C++17 con raylib.
 Incluye generación procedural de bloques, sistema de estados finitos,
 y mecánicas de juego desafiantes.
```

### Archivo: `data.tar.xz`

Contiene el **árbol de archivos** a instalar:

```
usr/
├── bin/
│   └── trampastruenos
└── share/
    ├── trampastruenos/
    │   └── assets/
    │       └── sprites/
    │           ├── player.png
    │           ├── block.png
    │           └── background.png
    ├── doc/
    │   └── trampastruenos/
    │       ├── README.md
    │       ├── changelog.gz
    │       └── copyright
    ├── pixmaps/
    │   └── trampastruenos.png
    └── applications/
        └── trampastruenos.desktop
```

---

## 🗄️ Base de Datos `dpkg`

### Ubicación: `/var/lib/dpkg/`

Cuando instalas un paquete con `dpkg` o `apt`, la información se almacena en:

```
/var/lib/dpkg/
├── status              # Base de datos de paquetes instalados
├── info/
│   ├── trampastruenos.list      # Lista de archivos instalados
│   ├── trampastruenos.md5sums   # Checksums
│   ├── trampastruenos.control   # Metadata
│   └── trampastruenos.postinst  # Scripts de mantenimiento
└── available           # Paquetes disponibles en repositorios
```

### Archivo: `/var/lib/dpkg/info/trampastruenos.list`

Lista de **todos los archivos instalados**:

```
/usr/bin/trampastruenos
/usr/share/trampastruenos/assets/sprites/player.png
/usr/share/trampastruenos/assets/sprites/block.png
/usr/share/doc/trampastruenos/README.md
/usr/share/doc/trampastruenos/copyright
/usr/share/pixmaps/trampastruenos.png
/usr/share/applications/trampastruenos.desktop
```

**Comandos útiles:**

```bash
# Ver archivos instalados por un paquete
dpkg -L trampastruenos

# Buscar qué paquete instaló un archivo
dpkg -S /usr/bin/trampastruenos
# Output: trampastruenos: /usr/bin/trampastruenos

# Ver estado del paquete
dpkg -l trampastruenos
# ii = installed + configured

# Verificar integridad de archivos
debsums trampastruenos
```

### Archivo: `/var/lib/dpkg/status`

Base de datos central de **todos los paquetes instalados**:

```
Package: trampastruenos
Status: install ok installed
Priority: optional
Section: games
Installed-Size: 5120
Maintainer: Naoufal Charafat <nc25@alu.ua.es>
Architecture: amd64
Version: 1.0.0-1
Depends: libc6 (>= 2.31), libstdc++6 (>= 11), libx11-6, libxrandr2, libxinerama1, libxcursor1, libxi6, libgl1
Description: Trampas y Truenos - Videojuego 2D de plataformas
 Un videojuego 2D de plataformas desarrollado en C++17 con raylib.
 Incluye generación procedural de bloques, sistema de estados finitos,
 y mecánicas de juego desafiantes.
```

---

## 🔍 Validación con `lintian`

### ¿Qué es lintian?

**lintian** es el validador oficial de paquetes Debian que verifica el cumplimiento de las **Debian Policy**.

### Niveles de Severidad

| Nivel | Código | Significado | Acción |
|-------|--------|-------------|--------|
| **Error** | `E:` | Violación crítica de políticas | ❌ DEBE corregirse |
| **Warning** | `W:` | Problema potencial | ⚠️ Revisar y corregir si es relevante |
| **Info** | `I:` | Información, no es problema | ℹ️ Opcional |
| **Pedantic** | `P:` | Sugerencia de mejora | 💡 Opcional (activar con `-p`) |

### Uso de lintian

```bash
# Validación estándar
lintian trampastruenos_1.0.0-1_amd64.deb

# Validación pedantic (más estricta)
lintian -p trampastruenos_1.0.0-1_amd64.deb

# Validación con info extra
lintian -i -I trampastruenos_1.0.0-1_amd64.deb

# Validación solo de errores
lintian --fail-on error trampastruenos_1.0.0-1_amd64.deb
```

### Errores Comunes y Soluciones

#### Error: `binary-without-manpage`

```
E: trampastruenos: binary-without-manpage usr/bin/trampastruenos
```

**Solución:**
- Crear un manpage en `debian/trampastruenos.1`
- `dh_installman` lo instalará automáticamente

```bash
# Generar manpage con help2man
help2man -o debian/trampastruenos.1 ./trampastruenos
```

#### Warning: `hardening-no-pie`

```
W: trampastruenos: hardening-no-pie usr/bin/trampastruenos
```

**Solución:**
- Habilitar PIE (Position Independent Executable) en el Makefile:

```makefile
CXXFLAGS += -fPIE
LDFLAGS += -pie
```

#### Warning: `desktop-entry-lacks-icon-entry`

```
W: trampastruenos: desktop-entry-lacks-icon-entry usr/share/applications/trampastruenos.desktop
```

**Solución:**
- Añadir `Icon=trampastruenos` en el archivo `.desktop`
- Instalar el icono en `/usr/share/pixmaps/trampastruenos.png`

---

## 🚀 Flujo de Trabajo Completo

### 1. Preparación del Entorno

```bash
# Instalar herramientas de empaquetado
sudo apt-get install devscripts debhelper dh-make lintian

# Configurar variables de entorno
export DEBEMAIL="nc25@alu.ua.es"
export DEBFULLNAME="Naoufal Charafat"

# Añadir a ~/.bashrc para persistencia
echo 'export DEBEMAIL="nc25@alu.ua.es"' >> ~/.bashrc
echo 'export DEBFULLNAME="Naoufal Charafat"' >> ~/.bashrc
```

### 2. Inicializar `debian/`

```bash
# Navegar al proyecto
cd Trampas-y-Truenos/

# Inicializar debian/ (solo primera vez)
dh_make --native --single --packagename trampastruenos_1.0.0

# Editar archivos generados:
# - debian/control (dependencias, descripción)
# - debian/rules (sobrescribir dh_auto_install)
# - debian/changelog (versiones)
# - debian/copyright (licencia MIT)
```

### 3. Construir el Paquete

```bash
# Construcción completa con validación
debuild -us -uc

# Resultado: trampastruenos_1.0.0-1_amd64.deb en directorio padre
cd ..
ls -lh trampastruenos_1.0.0-1_amd64.deb
```

### 4. Validación

```bash
# Validar con lintian
lintian -i -I trampastruenos_1.0.0-1_amd64.deb

# Inspeccionar contenido
dpkg -c trampastruenos_1.0.0-1_amd64.deb | less

# Inspeccionar metadata
dpkg -I trampastruenos_1.0.0-1_amd64.deb
```

### 5. Testing Local

```bash
# Instalar en entorno limpio (VM o Docker)
sudo dpkg -i trampastruenos_1.0.0-1_amd64.deb

# Resolver dependencias si faltan
sudo apt install -f

# Ejecutar el juego
trampastruenos

# Verificar instalación
dpkg -L trampastruenos
debsums trampastruenos
```

### 6. Publicación

```bash
# Crear release en GitHub
git tag -a v1.0.0 -m "Release version 1.0.0"
git push origin v1.0.0

# Subir el .deb como release asset en:
# https://github.com/Naoufal-Charafat/Trampas-y-Truenos/releases/new

# Generar SHA256 checksum
sha256sum trampastruenos_1.0.0-1_amd64.deb > trampastruenos_1.0.0-1_amd64.deb.sha256
```

---

## 📚 Referencias y Recursos

### Documentación Oficial Debian

- **Debian Policy Manual**: https://www.debian.org/doc/debian-policy/
- **Debian New Maintainers' Guide**: https://www.debian.org/doc/manuals/maint-guide/
- **Debian Developer's Reference**: https://www.debian.org/doc/manuals/developers-reference/
- **debhelper Manual**: `man debhelper`

### Herramientas

- **dh_make**: https://packages.debian.org/dh-make
- **debuild**: https://manpages.debian.org/devscripts
- **lintian**: https://lintian.debian.org/

### Proyectos de Referencia

- **broken-bird** ([@antoniorv6](https://github.com/antoniorv6)): https://github.com/antoniorv6/broken-bird
  - Videojuego C++ + raylib empaquetado como `.deb`
  - Inspiración arquitectónica para este proyecto

### Filesystem Hierarchy Standard (FHS)

- **FHS 3.0**: https://refspecs.linuxfoundation.org/FHS_3.0/fhs/index.html

---

## 🤝 Contribuciones

Si deseas mejorar el proceso de empaquetado:

1. Lee este documento completo
2. Consulta `debian/` para entender la estructura actual
3. Abre un issue para discutir cambios propuestos
4. Envía un Pull Request con tus mejoras

**Áreas de mejora futuras:**
- ✅ **GitHub Actions para construcción automatizada** → ✅ Implementado (ver `.github/workflows/release-packaging.yml`)
- ✅ **Generación automática de checksums (SHA256, MD5)** → ✅ Implementado en workflow
- 🔐 Firma GPG de paquetes para mayor seguridad
- 📦 Soporte para múltiples arquitecturas (arm64, armhf)
- 📊 Creación de repositorio APT propio

---

## 🤖 Automatización con GitHub Actions

### Sistema de Empaquetado Automático

Hemos implementado un workflow de **GitHub Actions** que automatiza completamente la generación y publicación de paquetes `.deb`:

**Archivo:** `.github/workflows/release-packaging.yml`

### 🎯 Triggers del Workflow

El workflow se ejecuta automáticamente en dos escenarios:

1. **Al crear un Release en GitHub** (`on: release: types: [created]`)
   - Genera el `.deb` y lo adjunta automáticamente al release
   - Genera checksums SHA256 y MD5
   - Los usuarios pueden descargar directamente desde GitHub Releases

2. **Al hacer push de tags `v*`** (`on: push: tags: ['v*']`)
   - Genera el `.deb` como artefacto para testing
   - Útil para probar antes de crear un release oficial

### 🏗️ Proceso Automatizado

```
GitHub Release/Tag
        ↓
┌─────────────────────────────────────────────┐
│  GitHub Actions Runner (ubuntu-latest)       │
├─────────────────────────────────────────────┤
│  1. Checkout código                          │
│  2. Configurar cache de ccache               │
│  3. Instalar dependencias (debhelper, etc.)  │
│  4. Compilar con ccache (make USE_CCACHE=1)  │
│  5. Generar paquete .deb (make dist)         │
│  6. Validar con lintian                      │
│  7. Generar checksums (SHA256, MD5)          │
│  8. Subir assets al release                  │
└─────────────────────────────────────────────┘
        ↓
Paquetes Disponibles en GitHub Releases:
  - trampastruenos-vX.X.X-amd64.deb
  - trampastruenos-vX.X.X-amd64.deb.sha256
  - trampastruenos-vX.X.X-amd64.deb.md5
```

### ✅ Ventajas del Workflow Automatizado

| Ventaja | Descripción |
|---------|-------------|
| **🚀 Cero intervención manual** | Crear un release → paquete .deb generado automáticamente |
| **⚡ Compilación optimizada** | ccache reduce tiempos de compilación (~70% más rápido tras primera build) |
| **🔐 Verificación de integridad** | Checksums SHA256 y MD5 generados automáticamente |
| **📦 Distribución instantánea** | Paquetes disponibles inmediatamente en GitHub Releases |
| **✅ Validación automática** | lintian se ejecuta en cada build |
| **🔄 Reproducibilidad** | Entorno limpio en cada ejecución |

### 📊 Optimizaciones Implementadas

#### 1. Cache de ccache

```yaml
- name: Configurar cache de ccache
  uses: actions/cache@v3
  with:
    path: ~/.ccache
    key: ${{ runner.os }}-ccache-${{ hashFiles('**/*.cpp', '**/*.hpp') }}
    restore-keys: |
      ${{ runner.os }}-ccache-
```

**Resultado:** Compilaciones subsecuentes ~70% más rápidas.

#### 2. Compilación Paralela

```yaml
- name: Compilar proyecto con ccache
  run: make USE_CCACHE=1 all -j$(nproc)
```

**Resultado:** Utiliza todos los cores disponibles del runner (típicamente 2-4 cores).

#### 3. Detección Automática del .deb

```yaml
- name: Verificar paquete generado
  run: |
    DEB_FILE=$(find . -maxdepth 2 -name "*.deb" -type f ! -name "*dbgsym*.deb" | head -1)
    echo "DEB_FILE=$DEB_FILE" >> $GITHUB_ENV
```

**Resultado:** El workflow encuentra automáticamente el `.deb` generado sin hardcodear nombres.

### 🧪 Testing del Workflow

Consulta la documentación completa de testing:

👉 **[.github/workflows/TESTING_WORKFLOW.md](.github/workflows/TESTING_WORKFLOW.md)**

**Quick start para testing:**

```bash
# 1. Crear un tag de prueba
git tag v0.1.0-test
git push origin v0.1.0-test

# 2. Verificar ejecución en GitHub Actions
# Ve a: https://github.com/Naoufal-Charafat/Trampas-y-Truenos/actions

# 3. Descargar artefacto generado desde Actions
# (Artifacts → trampastruenos-deb-v0.1.0-test)

# 4. Probar instalación
sudo apt install ./trampastruenos-*.deb
trampastruenos

# 5. Limpiar tag de prueba
git tag -d v0.1.0-test
git push --delete origin v0.1.0-test
```

### 📦 Cómo Usuarios Descargan el Paquete

Una vez que creas un release (ej. `v1.0.0`), los usuarios pueden:

```bash
# 1. Descargar desde GitHub Releases
wget https://github.com/Naoufal-Charafat/Trampas-y-Truenos/releases/download/v1.0.0/trampastruenos-v1.0.0-amd64.deb

# 2. Verificar integridad (opcional pero recomendado)
wget https://github.com/Naoufal-Charafat/Trampas-y-Truenos/releases/download/v1.0.0/trampastruenos-v1.0.0-amd64.deb.sha256
sha256sum -c trampastruenos-v1.0.0-amd64.deb.sha256

# 3. Instalar
sudo apt install ./trampastruenos-v1.0.0-amd64.deb

# 4. Ejecutar
trampastruenos
```

### 🔄 Flujo de Release Completo

**Para desarrolladores:**

```bash
# 1. Asegurarse de estar en dev
git checkout dev

# 2. Actualizar debian/changelog
dch -v 1.1.0-1
# Editar: agregar cambios de esta versión

# 3. Commit y push
git add debian/changelog
git commit -m "Release 1.1.0"
git push origin dev

# 4. Crear tag
git tag -a v1.1.0 -m "Release version 1.1.0"
git push origin v1.1.0

# 5. Crear Release en GitHub
# Ve a: https://github.com/Naoufal-Charafat/Trampas-y-Truenos/releases/new
# - Tag: v1.1.0
# - Title: Trampas y Truenos v1.1.0
# - Description: Changelog y notas
# - Publish release

# 6. GitHub Actions se encarga del resto automáticamente
# En ~5 minutos, el .deb estará disponible en el release
```

---

<div align="center">

### 📦 Documento Técnico de Empaquetado

**Versión:** 1.0  
**Última actualización:** Enero 2025  
**Autor:** Naoufal Charafat (@Naoufal-Charafat)

[🔙 Volver al README principal](README.md)

</div>
