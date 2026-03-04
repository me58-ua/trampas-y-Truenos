#!/bin/bash
# test-package.sh - Script de validación del paquete .deb
# Parte del proyecto Trampas y Truenos

set -e

# Colores
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m'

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
echo "║   🔍 TEST PACKAGE - Trampas y Truenos                     ║"
echo "║   Validación completa del paquete .deb                    ║"
echo "╚════════════════════════════════════════════════════════════╝"
echo -e "${NC}"

# Cargar configuración
if [ -f "debian/package.conf" ]; then
    source debian/package.conf
else
    log_error "No se encontró debian/package.conf"
    exit 1
fi

PACKAGE_FILE="../$(get_package_filename)"

# Verificar que el paquete existe
if [ ! -f "$PACKAGE_FILE" ]; then
    log_error "No se encontró el paquete: $PACKAGE_FILE"
    log_info "Ejecuta primero: ./Scripts/build-package.sh"
    exit 1
fi

log_info "Paquete a validar: $PACKAGE_FILE"
echo ""

# Test 1: Verificar estructura del archivo .deb
log_info "Test 1: Verificando estructura del archivo .deb..."
if ar t "$PACKAGE_FILE" | grep -q "debian-binary"; then
    log_success "Estructura .deb válida (formato AR)"
else
    log_error "Estructura .deb inválida"
    exit 1
fi

# Test 2: Inspeccionar metadata
log_info "Test 2: Inspeccionando metadata del paquete..."
echo ""
dpkg-deb -I "$PACKAGE_FILE"
echo ""

# Test 3: Listar contenido del paquete
log_info "Test 3: Listando contenido del paquete..."
echo ""
CONTENT=$(dpkg-deb -c "$PACKAGE_FILE")
echo "$CONTENT"
echo ""

# Test 4: Verificar archivos críticos
log_info "Test 4: Verificando archivos críticos..."

declare -A REQUIRED_FILES=(
    ["./usr/games/trampastruenos"]="Ejecutable principal"
    ["./usr/share/trampastruenos/"]="Directorio de assets"
    ["./usr/share/doc/trampastruenos/"]="Directorio de documentación"
)

ALL_OK=true
for file in "${!REQUIRED_FILES[@]}"; do
    if echo "$CONTENT" | grep -q "$file"; then
        log_success "${REQUIRED_FILES[$file]}: $file"
    else
        log_error "${REQUIRED_FILES[$file]} NO encontrado: $file"
        ALL_OK=false
    fi
done

if [ "$ALL_OK" = false ]; then
    log_error "Faltan archivos críticos en el paquete"
    exit 1
fi

# Test 5: Verificar adherencia a FHS
log_info "Test 5: Verificando adherencia a FHS (Filesystem Hierarchy Standard)..."
FORBIDDEN_PATHS=("/usr/local" "/opt" "/home")
FHS_OK=true

for forbidden in "${FORBIDDEN_PATHS[@]}"; do
    if echo "$CONTENT" | grep -q "$forbidden"; then
        log_warning "Ruta no recomendada encontrada: $forbidden"
        FHS_OK=false
    fi
done

if [ "$FHS_OK" = true ]; then
    log_success "Adherencia a FHS correcta"
else
    log_warning "Se encontraron rutas no recomendadas (revisa arriba)"
fi

# Test 6: Validación con lintian
log_info "Test 6: Validación con lintian (políticas Debian)..."
echo ""

if lintian -i -I "$PACKAGE_FILE" 2>&1 | tee /tmp/lintian-output.txt; then
    ERRORS=$(grep -c "^E:" /tmp/lintian-output.txt || true)
    WARNINGS=$(grep -c "^W:" /tmp/lintian-output.txt || true)
    
    echo ""
    if [ "$ERRORS" -eq 0 ]; then
        log_success "Sin errores críticos de lintian"
    else
        log_error "Lintian encontró $ERRORS errores críticos"
        exit 1
    fi
    
    if [ "$WARNINGS" -gt 0 ]; then
        log_warning "Lintian encontró $WARNINGS warnings (revisar pero no críticos)"
    fi
else
    log_warning "Lintian detectó problemas (revisa output arriba)"
fi

# Test 7: Verificar tamaño del paquete
log_info "Test 7: Verificando tamaño del paquete..."
PACKAGE_SIZE_BYTES=$(stat -c%s "$PACKAGE_FILE")
PACKAGE_SIZE_MB=$(echo "scale=2; $PACKAGE_SIZE_BYTES / 1048576" | bc)

echo "Tamaño: ${PACKAGE_SIZE_MB} MB"

if (( $(echo "$PACKAGE_SIZE_MB > 100" | bc -l) )); then
    log_warning "Paquete muy grande (>${PACKAGE_SIZE_MB}MB), considera optimización"
else
    log_success "Tamaño del paquete razonable"
fi

# Test 8: Verificar dependencias declaradas
log_info "Test 8: Verificando dependencias declaradas..."
DEPENDS=$(dpkg-deb -f "$PACKAGE_FILE" Depends)
echo "Dependencias: $DEPENDS"

if echo "$DEPENDS" | grep -q "libc6"; then
    log_success "Dependencias básicas presentes (libc6)"
else
    log_warning "No se detectaron dependencias básicas (revisa \${shlibs:Depends})"
fi

# Resumen final
echo ""
echo -e "${GREEN}"
echo "╔════════════════════════════════════════════════════════════╗"
echo "║   ✅ VALIDACIÓN COMPLETADA                                ║"
echo "╚════════════════════════════════════════════════════════════╝"
echo -e "${NC}"
echo ""
echo "Paquete validado: $PACKAGE_FILE"
echo "Tamaño: ${PACKAGE_SIZE_MB} MB"
echo ""
echo "Próximos pasos:"
echo "  1. Testing de instalación local: sudo dpkg -i $PACKAGE_FILE"
echo "  2. Testing en Docker: ./Scripts/test-in-docker.sh"
echo "  3. Si todo funciona, publicar en GitHub Releases"
echo ""
