#!/bin/bash
# build-package.sh - Script de construcción automatizada del paquete .deb
# Parte del proyecto Trampas y Truenos

set -e  # Salir si cualquier comando falla

# Colores para output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Funciones de logging
log_info() {
    echo -e "${BLUE}ℹ️  $1${NC}"
}

log_success() {
    echo -e "${GREEN}✅ $1${NC}"
}

log_warning() {
    echo -e "${YELLOW}⚠️  $1${NC}"
}

log_error() {
    echo -e "${RED}❌ $1${NC}"
}

# Banner
echo -e "${BLUE}"
echo "╔════════════════════════════════════════════════════════════╗"
echo "║   📦 BUILD PACKAGE - Trampas y Truenos                    ║"
echo "║   Construcción automatizada del paquete .deb              ║"
echo "╚════════════════════════════════════════════════════════════╝"
echo -e "${NC}"

# Cargar configuración
if [ -f "debian/package.conf" ]; then
    source debian/package.conf
    log_info "Configuración cargada desde debian/package.conf"
else
    log_error "No se encontró debian/package.conf"
    exit 1
fi

PACKAGE_FILE=$(get_package_filename)

# Verificar que estamos en el directorio correcto
if [ ! -f "Makefile" ] || [ ! -d "src" ]; then
    log_error "Este script debe ejecutarse desde el directorio raíz del proyecto"
    exit 1
fi

# Verificar herramientas necesarias
log_info "Verificando herramientas necesarias..."
for tool in debuild lintian dpkg-deb; do
    if ! command -v $tool &> /dev/null; then
        log_error "$tool no está instalado. Instala: sudo apt-get install devscripts lintian"
        exit 1
    fi
done
log_success "Todas las herramientas están disponibles"

# Limpieza previa
log_info "Limpiando archivos de construcción anteriores..."
make clean 2>/dev/null || true
rm -rf debian/trampastruenos/
rm -rf debian/.debhelper/
rm -rf debian/files
rm -f debian/debhelper-build-stamp
rm -f debian/trampastruenos.substvars
rm -f ../${PACKAGE_NAME}_*.deb
rm -f ../${PACKAGE_NAME}_*.buildinfo
rm -f ../${PACKAGE_NAME}_*.changes
log_success "Limpieza completada"

# Construir el paquete
log_info "Construyendo paquete ${PACKAGE_FILE}..."
echo ""

if debuild -us -uc; then
    log_success "Paquete construido exitosamente"
else
    log_error "Falló la construcción del paquete"
    exit 1
fi

# Verificar que el .deb se creó
if [ -f "../${PACKAGE_FILE}" ]; then
    log_success "Archivo .deb creado: ../${PACKAGE_FILE}"
    
    # Mostrar información del paquete
    echo ""
    log_info "Información del paquete:"
    dpkg-deb -I "../${PACKAGE_FILE}" | grep -E "Package|Version|Architecture|Depends|Description" || true
    
    # Mostrar contenido del paquete
    echo ""
    log_info "Contenido del paquete:"
    dpkg-deb -c "../${PACKAGE_FILE}" | head -20
    
    # Mostrar tamaño
    PACKAGE_SIZE=$(du -h "../${PACKAGE_FILE}" | cut -f1)
    echo ""
    log_info "Tamaño del paquete: ${PACKAGE_SIZE}"
    
else
    log_error "No se encontró el archivo .deb generado"
    exit 1
fi

# Validar con lintian
echo ""
log_info "Validando paquete con lintian..."
if lintian -i -I "../${PACKAGE_FILE}"; then
    log_success "Validación lintian completada (revisa warnings arriba)"
else
    log_warning "Lintian detectó problemas (no críticos si son warnings)"
fi

# Resumen final
echo ""
echo -e "${GREEN}"
echo "╔════════════════════════════════════════════════════════════╗"
echo "║   ✅ CONSTRUCCIÓN COMPLETADA                              ║"
echo "╚════════════════════════════════════════════════════════════╝"
echo -e "${NC}"
echo ""
echo "Paquete generado: ../${PACKAGE_FILE}"
echo ""
echo "Próximos pasos:"
echo "  1. Inspeccionar: dpkg -c ../${PACKAGE_FILE}"
echo "  2. Probar instalación: sudo dpkg -i ../${PACKAGE_FILE}"
echo "  3. Testing en Docker: ./Scripts/test-in-docker.sh"
echo "  4. Publicar en GitHub Releases"
echo ""
