# 🧪 Testing del Workflow de Release Packaging

Este documento describe cómo probar el workflow de empaquetado automático antes de usarlo en producción.

---

## 📋 Índice

1. [Testing Local](#-testing-local)
2. [Testing con Tags de Prueba](#-testing-con-tags-de-prueba)
3. [Testing con Release Draft](#-testing-con-release-draft)
4. [Verificación de Artefactos](#-verificación-de-artefactos)
5. [Resolución de Problemas](#-resolución-de-problemas)

---

## 🖥️ Testing Local

Antes de hacer push, puedes simular el flujo del workflow localmente:

### 1. Simular Compilación con ccache

```bash
# Limpiar y compilar con ccache (igual que en el workflow)
make USE_CCACHE=1 clean
make USE_CCACHE=1 all -j$(nproc)

# Verificar estadísticas de ccache
make ccache-info

# Mostrar información de compilación
make debug
```

**✅ Resultado esperado:**
- Compilación exitosa
- Ejecutable generado en `obj/game`
- Estadísticas de ccache mostrando hits/misses

### 2. Simular Generación del Paquete .deb

```bash
# Verificar que debuild funciona
cd /home/osboxes/Documents/Trampas-y-Truenos
make dist

# Verificar paquete generado
ls -lh ../trampastruenos_*.deb

# Inspeccionar paquete
dpkg-deb -I ../trampastruenos_*.deb
dpkg-deb -c ../trampastruenos_*.deb
```

**✅ Resultado esperado:**
- Archivo `.deb` generado en el directorio padre
- Metadatos correctos (version, maintainer, dependencias)
- Contenido esperado (ejecutable, assets, docs)

### 3. Simular Verificación con Lintian

```bash
# Ejecutar lintian (igual que en el workflow)
lintian ../trampastruenos_*.deb || true

# Revisar warnings (no deben ser críticos)
```

**✅ Resultado esperado:**
- Solo warnings menores (no errores críticos)
- Mismos warnings que en testing de Issue #53

### 4. Simular Generación de Checksums

```bash
# Generar checksums
DEB_FILE=$(find .. -maxdepth 1 -name "trampastruenos_*.deb" -type f ! -name "*dbgsym*" | head -1)

sha256sum "$DEB_FILE" > "${DEB_FILE}.sha256"
md5sum "$DEB_FILE" > "${DEB_FILE}.md5"

# Verificar checksums
echo "=== SHA256 ==="
cat "${DEB_FILE}.sha256"

echo "=== MD5 ==="
cat "${DEB_FILE}.md5"

# Verificar integridad
sha256sum -c "${DEB_FILE}.sha256"
```

**✅ Resultado esperado:**
- Archivos `.sha256` y `.md5` generados
- Verificación exitosa (`OK`)

---

## 🏷️ Testing con Tags de Prueba

Para probar el workflow en GitHub Actions sin crear un release real:

### 1. Crear un Tag de Prueba

```bash
# Asegurarse de estar en la rama correcta
git checkout feature/Entregable-2-empaquetado-de-software

# Crear un tag de prueba
git tag v0.1.0-test

# Hacer push del tag
git push origin v0.1.0-test
```

### 2. Verificar Ejecución en GitHub Actions

1. Ve a **Actions** en tu repositorio de GitHub
2. Busca el workflow **"Release Packaging"**
3. Verifica que se ejecutó con el trigger del tag `v0.1.0-test`

### 3. Revisar Logs del Workflow

Revisa cada step del workflow y verifica:

| Step | Verificación | Status |
|------|--------------|--------|
| **Checkout código** | Código clonado correctamente | ✅ PASADO |
| **Configurar cache de ccache** | Cache restaurado o creado | ✅ PASADO |
| **Instalar dependencias** | Todas las dependencias instaladas sin errores | ✅ PASADO |
| **Configurar ccache** | ccache configurado con max-size 1G | ✅ PASADO |
| **Compilar proyecto** | Compilación exitosa con `make USE_CCACHE=1` | ✅ PASADO |
| **Mostrar estadísticas ccache** | Estadísticas mostradas | ✅ PASADO |
| **Preparar entorno empaquetado** | Variables DEBEMAIL/DEBFULLNAME configuradas | ✅ PASADO |
| **Generar paquete .deb** | Paquete .deb generado sin errores | ✅ PASADO |
| **Verificar paquete** | dpkg-deb y lintian ejecutados correctamente | ✅ PASADO |
| **Generar checksums** | SHA256 y MD5 generados | ✅ PASADO |
| **Crear artefacto** | Artefacto subido (para tags) | ✅ PASADO |

### 4. Descargar y Verificar Artefacto

```bash
# Descargar el artefacto desde GitHub Actions
# (Ve a la página del workflow -> Artifacts -> descarga trampastruenos-deb-v0.1.0-test)

# Extraer el zip descargado
unzip trampastruenos-deb-v0.1.0-test.zip

# Verificar contenido
ls -lh

# Verificar checksum
sha256sum -c *.sha256

# Instalar y probar
sudo apt install ./trampastruenos-*.deb
trampastruenos
```

**✅ Resultado esperado:**
- Artefacto descargado correctamente
- Checksum verificado (`OK`)
- Instalación y ejecución exitosas

### 5. Limpiar Tag de Prueba

```bash
# Eliminar tag local
git tag -d v0.1.0-test

# Eliminar tag remoto
git push --delete origin v0.1.0-test
```

---

## 🚀 Testing con Release Draft

Para probar el flujo completo con releases (sin publicar):

### 1. Crear un Release Draft en GitHub

1. Ve a **Releases** → **Draft a new release**
2. Configura:
   - **Tag**: `v0.1.0-draft-test` (crear tag nuevo)
   - **Target**: `feature/Entregable-2-empaquetado-de-software`
   - **Title**: `v0.1.0 Draft Test`
   - **Description**: Descripción del release de prueba
   - ✅ **Set as a pre-release** (marcar)
   - ⚠️ **NO marcar "Set as latest release"**
3. Click **Publish release**

### 2. Verificar Ejecución del Workflow

El workflow se ejecutará automáticamente al publicar el release:

1. Ve a **Actions** → **Release Packaging**
2. Verifica que se ejecutó con el trigger `release: [created]`
3. Revisa los logs (igual que en el testing con tags)

### 3. Verificar Assets del Release

Una vez completado el workflow, ve al release y verifica:

**✅ Assets esperados:**
- `trampastruenos-v0.1.0-draft-test-amd64.deb`
- `trampastruenos-v0.1.0-draft-test-amd64.deb.sha256`
- `trampastruenos-v0.1.0-draft-test-amd64.deb.md5`

### 4. Descargar y Verificar

```bash
# Descargar paquete y checksums desde el release
wget https://github.com/Naoufal-Charafat/Trampas-y-Truenos/releases/download/v0.1.0-draft-test/trampastruenos-v0.1.0-draft-test-amd64.deb
wget https://github.com/Naoufal-Charafat/Trampas-y-Truenos/releases/download/v0.1.0-draft-test/trampastruenos-v0.1.0-draft-test-amd64.deb.sha256

# Verificar integridad
sha256sum -c trampastruenos-v0.1.0-draft-test-amd64.deb.sha256

# Instalar y probar
sudo apt install ./trampastruenos-v0.1.0-draft-test-amd64.deb
trampastruenos
```

**✅ Resultado esperado:**
- Descarga exitosa desde GitHub Releases
- Checksum verificado (`OK`)
- Instalación y ejecución correctas

### 5. Limpiar Release Draft

Si todo funciona correctamente:

1. Ve al release `v0.1.0-draft-test`
2. Click **Delete release**
3. Confirma eliminación

```bash
# Eliminar tag asociado
git tag -d v0.1.0-draft-test
git push --delete origin v0.1.0-draft-test
```

---

## ✅ Verificación de Artefactos

### Checklist de Verificación del Paquete .deb

Usa este checklist para verificar cada paquete generado:

- [x] **Tamaño razonable**: ~500 KB - 2 MB (sin dbgsym) ✅ 445 KB
- [x] **Metadatos correctos**:
  ```bash
  dpkg-deb -I paquete.deb
  ```
  - [x] Package: trampastruenos ✅
  - [x] Version: X.X.X-Y ✅ 1.0.0-1
  - [x] Architecture: amd64 ✅
  - [x] Maintainer: configurado correctamente ✅
  - [x] Depends: libc6, libgcc-s1, libstdc++6 ✅

- [x] **Contenido esperado**:
  ```bash
  dpkg-deb -c paquete.deb
  ```
  - [x] `/usr/games/trampastruenos` (ejecutable) ✅
  - [x] `/usr/share/trampastruenos/assets/sprites/` (assets) ✅
  - [x] `/usr/share/doc/trampastruenos/` (documentación) ✅

- [x] **Lintian sin errores críticos**:
  ```bash
  lintian paquete.deb
  ```
  - [x] Solo warnings menores (no errores E:) ✅

- [x] **Checksums válidos**:
  ```bash
  sha256sum -c paquete.deb.sha256
  md5sum -c paquete.deb.md5
  ```
  - [x] Ambos verificados (`OK`) ✅

- [x] **Instalación exitosa**:
  ```bash
  sudo apt install ./paquete.deb
  ```
  - [x] Sin errores de dependencias ✅
  - [x] Ejecutable instalado correctamente ✅

- [x] **Ejecución funcional**:
  ```bash
  trampastruenos
  ```
  - [x] El juego arranca sin errores ✅ (testing en Docker)
  - [x] Assets cargados correctamente ✅

- [x] **Desinstalación limpia**:
  ```bash
  sudo apt remove trampastruenos
  ```
  - [x] Sin residuos en `/usr/bin/`, `/usr/share/` ✅

---

## 🔧 Resolución de Problemas

### Problema: Compilación falla en GitHub Actions

**Síntomas:**
- Step "Compilar proyecto con ccache" falla
- Error: `fatal error: raylib.h: No such file or directory`

**Solución:**
```yaml
# Verificar que libraylib-dev está en las dependencias
- name: Instalar dependencias del sistema
  run: |
    sudo apt-get update
    sudo apt-get install -y libraylib-dev
```

---

### Problema: Archivo .deb no encontrado

**Síntomas:**
- Step "Verificar paquete generado" reporta: `No se encontró archivo .deb`
- Variable `DEB_FILE` está vacía

**Solución:**
1. Verificar que `make dist` se ejecutó correctamente
2. Revisar logs de debuild
3. Comprobar que `debian/` existe y está correctamente configurado

```bash
# Debugging local
make dist
ls -la ../*.deb
find . -maxdepth 2 -name "*.deb" -type f
```

---

### Problema: Upload a Release falla

**Síntomas:**
- Step "Subir paquete .deb al release" falla
- Error: `Resource not accessible by integration`

**Posibles causas y soluciones:**

1. **Permisos insuficientes del GITHUB_TOKEN**:
   - Ve a Settings → Actions → General
   - Workflow permissions → Selecciona "Read and write permissions"

2. **Variable DEB_FILE no propagada correctamente**:
   ```yaml
   # Asegurarse de exportar DEB_FILE
   echo "DEB_FILE=$DEB_FILE" >> $GITHUB_ENV
   ```

3. **Usar actions/upload-release-asset@v1 deprecado**:
   - Considera migrar a `gh release upload` o `actions/upload-artifact@v4`

---

### Problema: Checksums no verifican

**Síntomas:**
- `sha256sum -c archivo.sha256` falla
- Error: `FAILED`

**Solución:**
1. Regenerar checksums localmente:
   ```bash
   sha256sum paquete.deb > paquete.deb.sha256
   md5sum paquete.deb > paquete.deb.md5
   ```

2. Verificar que el archivo no se corrompió durante descarga:
   ```bash
   wget -c URL  # -c para continuar descargas interrumpidas
   ```

---

### Problema: ccache no mejora tiempos

**Síntomas:**
- Compilación siempre tarda lo mismo
- `make ccache-info` muestra 0% hit rate

**Solución:**
1. Verificar que la cache está configurada correctamente:
   ```yaml
   - name: Configurar cache de ccache
     uses: actions/cache@v3
     with:
       path: ~/.ccache
       key: ${{ runner.os }}-ccache-${{ hashFiles('**/*.cpp', '**/*.hpp') }}
   ```

2. Forzar rebuild para poblar cache:
   ```bash
   make USE_CCACHE=1 clean all
   ```

3. Verificar que ccache está en el PATH:
   ```bash
   which ccache
   ccache --version
   ```

---

## 📊 Métricas de Éxito

### Benchmarks Esperados

| Métrica | Primera Ejecución | Con Cache |
|---------|-------------------|-----------|
| **Tiempo compilación** | ~2-3 min | ~30-60 seg |
| **ccache hit rate** | 0% | >80% |
| **Tiempo total workflow** | ~5-7 min | ~3-4 min |
| **Tamaño paquete .deb** | ~490 KB | ~490 KB |
| **Tamaño cache ccache** | ~50 MB | ~50-100 MB |

### KPIs del Workflow

- ✅ **Tasa de éxito**: >95%
- ✅ **Tiempo promedio**: <5 minutos
- ✅ **Artefactos generados**: 3 (deb, sha256, md5)
- ✅ **Cache hit rate**: >70% tras segunda ejecución

---

## 🎯 Próximos Pasos

Una vez que el workflow esté probado y validado:

1. **Crear un release real**:
   ```bash
   git tag v1.0.0
   git push origin v1.0.0
   ```

2. **Publicar release en GitHub**:
   - Tag: `v1.0.0`
   - Title: `Trampas y Truenos v1.0.0`
   - Description: Changelog y notas del release
   - ✅ Set as latest release

3. **Actualizar documentación**:
   - Actualizar README.md con enlaces al release actual
   - Agregar instrucciones de descarga e instalación

4. **Comunicar el release**:
   - Anunciar en Discussions del repositorio
   - Notificar a usuarios/testers

---

## 📚 Referencias

- [GitHub Actions - Workflow syntax](https://docs.github.com/en/actions/using-workflows/workflow-syntax-for-github-actions)
- [GitHub Actions - Cache](https://github.com/actions/cache)
- [ccache Manual](https://ccache.dev/manual/latest.html)
- [Debian Policy Manual](https://www.debian.org/doc/debian-policy/)
- [Lintian User Manual](https://lintian.debian.org/manual/index.html)

---

---

## ✅ Testing Completado Exitosamente

**Fecha del testing**: 20 Nov 2025  
**Workflow probado**: Release Packaging  
**Tag de prueba**: v0.1.0-test (eliminado tras testing exitoso)  
**Resultado**: ✅ **ÉXITO** - Todos los tests pasaron  
**Duración del workflow**: 2m 30s  
**Artefacto generado**: trampastruenos-deb-v0.1.0-test (445 KB)  

### Problemas Resueltos Durante Testing:

1. ✅ Deprecación de `actions/upload-artifact@v3` → Actualizado a v4
2. ✅ `libraylib-dev` no disponible en Ubuntu 24.04 → Usar vendor + deps OpenGL/X11
3. ✅ `build-essential` faltante → Agregado a dependencias
4. ✅ Archivo .deb no encontrado → Buscar en directorio padre `..`
5. ✅ Rutas relativas con `..` no permitidas en v4 → Copiar al directorio actual

**Estado del workflow**: ✅ **PRODUCTION READY**

---

**✅ Documento actualizado**: 20 Nov 2025  
**📌 Issue asociada**: #54 - Crear GitHub Action para empaquetado automático en releases
