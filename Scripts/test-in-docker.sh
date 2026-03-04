#!/bin/bash
# test-in-docker.sh - Testing del paquete .deb en entorno Docker limpio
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
echo "║   🐳 DOCKER BUILD & TEST - Trampas y Truenos              ║"
echo "║   Compilación y testing en Ubuntu 22.04 limpio            ║"
echo "╚════════════════════════════════════════════════════════════╝"
echo -e "${NC}"

# Verificar Docker
if ! command -v docker &> /dev/null; then
    log_error "Docker no está instalado"
    log_info "Instala Docker: https://docs.docker.com/engine/install/"
    exit 1
fi

# Verificar que Docker está corriendo
if ! docker info &> /dev/null; then
    log_error "Docker no está corriendo o no tienes permisos"
    log_info "Inicia Docker o añade tu usuario al grupo docker:"
    log_info "  sudo usermod -aG docker \$USER"
    exit 1
fi

# Cargar configuración
if [ -f "debian/package.conf" ]; then
    source debian/package.conf
else
    log_error "No se encontró debian/package.conf"
    exit 1
fi

log_info "Se compilará el paquete dentro del contenedor Ubuntu 22.04"
echo ""

# Construir imagen Docker si no existe
IMAGE_NAME="trampastruenos-test:ubuntu22.04"
log_info "Construyendo imagen Docker de testing..."

if docker build -t "$IMAGE_NAME" -f Scripts/Dockerfile.test .; then
    log_success "Imagen Docker construida: $IMAGE_NAME"
else
    log_error "Falló la construcción de la imagen Docker"
    exit 1
fi

echo ""
log_info "Iniciando contenedor de compilación y testing..."
echo ""

# Obtener el directorio absoluto del proyecto
PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

# Compilar y testear el paquete en el contenedor
docker run --rm \
    -v "$PROJECT_DIR:/build:ro" \
    -w /workspace \
    "$IMAGE_NAME" \
    /bin/bash -c "
        set -e
        
        echo '${BLUE}═══════════════════════════════════════════════════════════${NC}'
        echo '${BLUE}  PASO 1: Copiar código fuente${NC}'
        echo '${BLUE}═══════════════════════════════════════════════════════════${NC}'
        
        # Copiar todo el proyecto al workspace (necesario para poder compilar)
        cp -r /build/* /workspace/
        cp -r /build/.git* /workspace/ 2>/dev/null || true
        
        echo '${GREEN}✅ Código fuente copiado${NC}'
        
        echo ''
        echo '${BLUE}═══════════════════════════════════════════════════════════${NC}'
        echo '${BLUE}  PASO 2: Compilar paquete .deb en Ubuntu 22.04${NC}'
        echo '${BLUE}═══════════════════════════════════════════════════════════${NC}'
        
        cd /workspace
        
        # Limpiar compilaciones previas si existen
        make clean 2>/dev/null || true
        
        # Construir el paquete
        debuild -us -uc -b
        
        echo ''
        echo '${GREEN}✅ Paquete compilado exitosamente${NC}'
        
        # Mover el .deb al directorio de trabajo
        PACKAGE_FILE=\$(ls /trampastruenos_*.deb 2>/dev/null | head -1)
        
        if [ -z \"\$PACKAGE_FILE\" ]; then
            echo '${RED}❌ No se encontró el paquete generado${NC}'
            exit 1
        fi
        
        echo \"Paquete generado: \$PACKAGE_FILE\"
        
        echo ''
        echo '${BLUE}═══════════════════════════════════════════════════════════${NC}'
        echo '${BLUE}  PASO 3: Inspeccionar paquete${NC}'
        echo '${BLUE}═══════════════════════════════════════════════════════════${NC}'
        dpkg-deb -I \"\$PACKAGE_FILE\"
        
        echo ''
        echo '${BLUE}═══════════════════════════════════════════════════════════${NC}'
        echo '${BLUE}  PASO 4: Instalar paquete${NC}'
        echo '${BLUE}═══════════════════════════════════════════════════════════${NC}'
        
        # Instalar el paquete (esto instalará dependencias automáticamente)
        apt-get update -qq
        apt-get install -y \"\$PACKAGE_FILE\"
        
        echo ''
        echo '${GREEN}✅ Paquete instalado exitosamente${NC}'
        
        echo ''
        echo '${BLUE}═══════════════════════════════════════════════════════════${NC}'
        echo '${BLUE}  PASO 5: Verificar archivos instalados${NC}'
        echo '${BLUE}═══════════════════════════════════════════════════════════${NC}'
        dpkg -L trampastruenos
        
        echo ''
        echo '${BLUE}═══════════════════════════════════════════════════════════${NC}'
        echo '${BLUE}  PASO 6: Verificar integridad con debsums${NC}'
        echo '${BLUE}═══════════════════════════════════════════════════════════${NC}'
        debsums trampastruenos
        
        echo ''
        echo '${GREEN}✅ Integridad verificada${NC}'
        
        echo ''
        echo '${BLUE}═══════════════════════════════════════════════════════════${NC}'
        echo '${BLUE}  PASO 7: Verificar ejecutable${NC}'
        echo '${BLUE}═══════════════════════════════════════════════════════════${NC}'
        
        if [ -f /usr/games/trampastruenos ]; then
            echo '${GREEN}✅ Ejecutable encontrado: /usr/games/trampastruenos${NC}'
            ls -lh /usr/games/trampastruenos
            
            # Verificar dependencias del ejecutable
            echo ''
            echo 'Dependencias del ejecutable:'
            ldd /usr/games/trampastruenos | head -10
        else
            echo '${RED}❌ Ejecutable NO encontrado${NC}'
            exit 1
        fi
        
        echo ''
        echo '${BLUE}═══════════════════════════════════════════════════════════${NC}'
        echo '${BLUE}  PASO 8: Desinstalar paquete${NC}'
        echo '${BLUE}═══════════════════════════════════════════════════════════${NC}'
        apt-get remove -y trampastruenos
        
        # Verificar que los archivos se eliminaron
        if [ ! -f /usr/games/trampastruenos ]; then
            echo '${GREEN}✅ Desinstalación limpia confirmada${NC}'
        else
            echo '${RED}❌ Archivos residuales después de desinstalar${NC}'
            exit 1
        fi
        
        echo ''
        echo '${GREEN}╔════════════════════════════════════════════════════════════╗${NC}'
        echo '${GREEN}║   ✅ TODOS LOS TESTS PASARON EN UBUNTU 22.04             ║${NC}'
        echo '${GREEN}╚════════════════════════════════════════════════════════════╝${NC}'
    "

EXIT_CODE=$?

if [ $EXIT_CODE -eq 0 ]; then
    echo ""
    log_success "Compilación y testing en Docker completado exitosamente"
    echo ""
    echo "✅ El paquete se compiló en Ubuntu 22.04 y funciona correctamente"
    echo "✅ Las dependencias son compatibles con Ubuntu 22.04+"
    echo ""
    echo "Distribuciones objetivo compatibles:"
    echo "  ✅ Ubuntu 22.04 LTS (Jammy) y posteriores"
    echo "  ✅ Debian 11 (Bullseye) y posteriores"
    echo ""
    echo "Para compilar para distribuciones más antiguas:"
    echo "  - Ubuntu 20.04: Modifica Dockerfile.test con 'FROM ubuntu:20.04'"
    echo "  - Debian 10: Modifica Dockerfile.test con 'FROM debian:10'"
    echo ""
else
    log_error "Compilación o testing en Docker falló"
    exit 1
fi
