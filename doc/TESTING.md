# 🧪 Guía de Testing del Paquete .deb

Esta guía detalla el proceso completo de testing del paquete `.deb` de **Trampas y Truenos** en múltiples entornos.

---

## 🎯 Objetivos del Testing

El testing del paquete `.deb` garantiza:

1. ✅ **Dependencias completas**: Todas las librerías necesarias están declaradas
2. ✅ **Instalación limpia**: El paquete se instala sin errores en sistemas limpios
3. ✅ **Adherencia a FHS**: Los archivos están en las ubicaciones correctas
4. ✅ **Compatibilidad multi-distro**: Funciona en Ubuntu 20.04, 22.04, 24.04, Debian 11, 12
5. ✅ **Desinstalación completa**: No deja archivos residuales
6. ✅ **Integridad de archivos**: Checksums MD5 correctos

---

## 🔄 Flujo de Testing Completo

```
┌─────────────────────────────────────────────────────────────┐
│  1. CONSTRUCCIÓN DEL PAQUETE                                │
│     ./Scripts/build-package.sh                              │
│     • Limpia build anterior                                 │
│     • Ejecuta debuild                                       │
│     • Genera trampastruenos_1.0.0-1_amd64.deb               │
└────────────────────┬────────────────────────────────────────┘
                     │
                     ▼
┌─────────────────────────────────────────────────────────────┐
│  2. VALIDACIÓN ESTÁTICA                                     │
│     ./Scripts/test-package.sh                               │
│     • Inspecciona estructura del .deb                       │
│     • Verifica archivos críticos                            │
│     • Valida con lintian (políticas Debian)                 │
│     • Revisa adherencia a FHS                               │
└────────────────────┬────────────────────────────────────────┘
                     │
                     ▼
┌─────────────────────────────────────────────────────────────┐
│  3. TESTING EN DOCKER (Ubuntu 22.04)                        │
│     ./Scripts/test-in-docker.sh                             │
│     • Construye imagen Docker limpia                        │
│     • Instala el paquete en entorno aislado                 │
│     • Verifica dependencias automáticas                     │
│     • Ejecuta tests de integridad (debsums)                 │
│     • Desinstala y verifica limpieza                        │
└────────────────────┬────────────────────────────────────────┘
                     │
                     ▼
┌─────────────────────────────────────────────────────────────┐
│  4. TESTING MANUAL (Opcional)                               │
│     sudo dpkg -i trampastruenos_1.0.0-1_amd64.deb           │
│     trampastruenos                                          │
│     • Probar el juego manualmente                           │
│     • Verificar gráficos, sonido, controles                 │
└────────────────────┬────────────────────────────────────────┘
                     │
                     ▼
┌─────────────────────────────────────────────────────────────┐
│  5. TESTING MULTI-DISTRIBUCIÓN (CI/CD)                      │
│     GitHub Actions / GitLab CI                              │
│     • Testing automático en cada push                       │
│     • Matrix: Ubuntu 20.04, 22.04, 24.04, Debian 11, 12     │
└─────────────────────────────────────────────────────────────┘
```

---

## 📋 Scripts de Testing Disponibles

### 1. `build-package.sh` - Construcción Automatizada

**Uso:**
```bash
./Scripts/build-package.sh
```

**¿Qué hace?**
- Limpia archivos de construcción anteriores
- Ejecuta `debuild -us -uc` (sin firmar, para desarrollo)
- Valida con `lintian` automáticamente
- Muestra información del paquete generado

**Output:**
```
📦 BUILD PACKAGE - Trampas y Truenos
✅ Paquete construido exitosamente
📦 ../trampastruenos_1.0.0-1_amd64.deb (2.5 MB)
```

---

### 2. `test-package.sh` - Validación Estática

**Uso:**
```bash
./Scripts/test-package.sh
```

**Tests ejecutados:**

| Test | Descripción | Crítico |
|------|-------------|---------|
| **Test 1** | Verificar estructura AR del .deb | ✅ Sí |
| **Test 2** | Inspeccionar metadata (control) | ℹ️ Info |
| **Test 3** | Listar contenido del paquete | ℹ️ Info |
| **Test 4** | Verificar archivos críticos (`/usr/games/trampastruenos`) | ✅ Sí |
| **Test 5** | Adherencia a FHS (no debe usar `/usr/local/`, `/opt/`) | ⚠️ Warning |
| **Test 6** | Validación lintian (políticas Debian) | ✅ Sí |
| **Test 7** | Verificar tamaño del paquete | ⚠️ Warning |
| **Test 8** | Verificar dependencias declaradas | ✅ Sí |

**Output esperado:**
```
🔍 TEST PACKAGE - Trampas y Truenos
✅ Estructura .deb válida
✅ Archivos críticos presentes
✅ Adherencia a FHS correcta
✅ Sin errores críticos de lintian
⚠️  Lintian encontró 2 warnings (revisar pero no críticos)
```

---

### 3. `test-in-docker.sh` - Testing en Entorno Limpio

**Uso:**
```bash
./Scripts/test-in-docker.sh
```

**¿Por qué Docker?**

Docker proporciona un **entorno Ubuntu 22.04 completamente limpio**, sin paquetes adicionales que puedan ocultar dependencias faltantes.

**Tests ejecutados:**

```bash
# Dentro del contenedor Docker:
TEST 1: Inspeccionar paquete (dpkg-deb -I)
TEST 2: Instalar paquete (apt-get install)
  ↳ Verifica que apt resuelve todas las dependencias
TEST 3: Verificar archivos instalados (dpkg -L)
TEST 4: Verificar integridad (debsums)
  ↳ Checksums MD5 correctos
TEST 5: Verificar ejecutable y dependencias (ldd)
  ↳ Librerías compartidas detectadas
TEST 6: Desinstalar y verificar limpieza (apt-get remove)
  ↳ No debe dejar archivos residuales
```

**Output esperado:**
```
🐳 DOCKER TEST - Trampas y Truenos
✅ Paquete instalado exitosamente en Ubuntu 22.04
✅ Integridad verificada
✅ Desinstalación limpia confirmada
✅ TODOS LOS TESTS PASARON
```

---

## 🌍 Testing Multi-Distribución

### Distribuciones Objetivo

| Distribución | Versión | Libc6 | Estado |
|-------------|---------|-------|--------|
| **Ubuntu 20.04 LTS** | Focal Fossa | >= 2.31 | 🟢 Soportado |
| **Ubuntu 22.04 LTS** | Jammy Jellyfish | >= 2.35 | 🟢 Soportado |
| **Ubuntu 24.04 LTS** | Noble Numbat | >= 2.39 | 🟢 Soportado |
| **Debian 11** | Bullseye | >= 2.31 | 🟢 Soportado |
| **Debian 12** | Bookworm | >= 2.36 | 🟢 Soportado |

### Modificar Dockerfile para otras distribuciones

**Ubuntu 20.04:**
```dockerfile
FROM ubuntu:20.04
```

**Ubuntu 24.04:**
```dockerfile
FROM ubuntu:24.04
```

**Debian 11:**
```dockerfile
FROM debian:11
```

**Debian 12:**
```dockerfile
FROM debian:12
```

Luego ejecuta:
```bash
./Scripts/test-in-docker.sh
```

---

## 🔍 Checklist de Verificación Post-Instalación

### En el sistema de testing (Docker o VM):

```bash
# 1. Verificar que el paquete está instalado
dpkg -l | grep trampastruenos
# Output esperado: ii  trampastruenos  1.0.0-1  amd64

# 2. Listar archivos instalados
dpkg -L trampastruenos
# Debe mostrar:
#   /usr/games/trampastruenos
#   /usr/share/trampastruenos/assets/...
#   /usr/share/doc/trampastruenos/...

# 3. Verificar que el ejecutable existe
ls -lh /usr/games/trampastruenos
# Output esperado: -rwxr-xr-x 1 root root 2.1M /usr/games/trampastruenos

# 4. Verificar dependencias del ejecutable
ldd /usr/games/trampastruenos
# Debe mostrar todas las librerías compartidas (libGL, libX11, etc.)
# ❌ NO debe mostrar "not found" en ninguna línea

# 5. Verificar integridad con debsums
debsums trampastruenos
# Output esperado: todas las líneas muestran "OK"

# 6. Ver información del paquete
apt show trampastruenos
# Debe mostrar: Version, Description, Dependencies, Homepage

# 7. Probar ejecución (requiere display)
# Solo en entorno gráfico:
trampastruenos
# O para headless testing:
trampastruenos --version 2>&1 || echo "OK: requiere display"

# 8. Desinstalar
sudo apt remove trampastruenos

# 9. Verificar limpieza
ls /usr/games/trampastruenos
# Output esperado: "No such file or directory"

# 10. Purgar configuración
sudo apt purge trampastruenos
sudo apt autoremove
```

---

## 🐛 Problemas Comunes y Soluciones

### ❌ Error: "dependency problems"

```
dpkg: dependency problems prevent configuration of trampastruenos:
 trampastruenos depends on libxrandr2; however:
  Package libxrandr2 is not installed.
```

**Causa:** Falta una dependencia en `debian/control`.

**Solución:**
1. Verificar dependencias con `ldd obj/game`
2. Añadir la librería faltante a `Build-Depends` en `debian/control`
3. Reconstruir el paquete

---

### ❌ Error: "file not found" al ejecutar trampastruenos

```
bash: /usr/bin/trampastruenos: No such file or directory
```

**Causa:** El `Makefile` no instaló el ejecutable en la ubicación correcta.

**Solución:**
1. Verificar que `make install` usa `DESTDIR` correctamente
2. Revisar `debian/rules`: debe ejecutar `$(MAKE) install DESTDIR=...`
3. Verificar con `dpkg -L trampastruenos` que el archivo está en `/usr/games/`

---

### ❌ Warning lintian: "binary-without-manpage"

```
W: trampastruenos: binary-without-manpage usr/bin/trampastruenos
```

**Causa:** El paquete no incluye una página de manual.

**Solución (opcional):**
```bash
# Crear manpage con help2man
help2man -o debian/trampastruenos.1 ./obj/game

# O crear manualmente en debian/trampastruenos.1
# debhelper lo instalará automáticamente en /usr/share/man/man1/
```

---

### ❌ Error: "file conflicts" durante instalación

```
Unpacking trampastruenos (1.0.0-1) ...
dpkg: error processing archive trampastruenos_1.0.0-1_amd64.deb (--install):
 trying to overwrite '/usr/bin/trampastruenos', which is also in package old-version
```

**Causa:** Ya existe una versión anterior instalada.

**Solución:**
```bash
# Desinstalar versión anterior primero
sudo apt remove trampastruenos

# Luego instalar nueva versión
sudo apt install ./trampastruenos_1.0.0-1_amd64.deb
```

---

## 📊 Interpretación de Resultados de lintian

### Niveles de Severidad

| Código | Nivel | Significado | Acción |
|--------|-------|-------------|--------|
| `E:` | Error | Violación crítica de políticas | ❌ **DEBE** corregirse |
| `W:` | Warning | Problema potencial | ⚠️ Revisar y corregir si es relevante |
| `I:` | Info | Información, no es problema | ℹ️ Opcional |
| `P:` | Pedantic | Sugerencia de mejora (con `-p`) | 💡 Opcional |

### Warnings Comunes (No Críticos)

```
W: trampastruenos: binary-without-manpage usr/games/trampastruenos
```
→ El juego no tiene página de manual. Opcional para videojuegos.

Nota: Las páginas de manual para juegos deben instalarse en `/usr/share/man/man6/`
según la Debian Policy.

```
W: trampastruenos: hardening-no-pie usr/bin/trampastruenos
```
→ Ejecutable no compilado con PIE (Position Independent Executable). Mejora seguridad pero no crítico.

```
I: trampastruenos: changelog-file-missing-in-native-package
```
→ Falta `debian/changelog` en formato comprimido. Info, no crítico.

---

## 🚀 Automatización con GitHub Actions (Futuro)

### Workflow de CI/CD para testing automático

```yaml
# .github/workflows/package-test.yml
name: Test .deb Package

on: [push, pull_request]

jobs:
  build-and-test:
    strategy:
      matrix:
        distro: 
          - ubuntu:20.04
          - ubuntu:22.04
          - ubuntu:24.04
          - debian:11
          - debian:12
    
    runs-on: ubuntu-latest
    container: ${{ matrix.distro }}
    
    steps:
      - uses: actions/checkout@v3
      
      - name: Install build tools
        run: apt-get update && apt-get install -y devscripts debhelper lintian
      
      - name: Build package
        run: ./Scripts/build-package.sh
      
      - name: Test package
        run: ./Scripts/test-package.sh
      
      - name: Upload artifact
        uses: actions/upload-artifact@v3
        with:
          name: trampastruenos-${{ matrix.distro }}.deb
          path: ../*.deb
```

---

## 📝 Resumen de Comandos

```bash
# Construcción
./Scripts/build-package.sh

# Validación estática
./Scripts/test-package.sh

# Testing en Docker
./Scripts/test-in-docker.sh

# Instalación manual para testing
sudo dpkg -i ../trampastruenos_1.0.0-1_amd64.deb

# Verificar instalación
dpkg -L trampastruenos
debsums trampastruenos

# Desinstalar
sudo apt remove trampastruenos
```

---

<div align="center">

### 🧪 Testing Completo = Paquete Confiable

**Siempre testa en entorno limpio antes de publicar**

[🔙 Volver a PACKAGING.md](../PACKAGING.md)

</div>
