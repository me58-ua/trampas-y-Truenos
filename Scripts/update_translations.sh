#!/bin/bash

###############################################################################
# update_translations.sh
# 
# Script de automatización para gestionar traducciones de Trampas y Truenos
# usando GNU gettext.
#
# Uso:
#   ./Scripts/update_translations.sh [opción]
#
# Opciones:
#   extract      - Extraer textos del código fuente a trampastruenos.pot
#   update       - Actualizar archivos .po con nuevos textos de .pot
#   compile      - Compilar archivos .po a .mo
#   new <locale> - Crear nueva traducción para un idioma
#   all          - Ejecutar extract, update y compile
#   validate     - Validar sintaxis de archivos .po
#
###############################################################################

set -e  # Salir si hay errores

PROJECT_NAME="trampastruenos"
POT_FILE="locale/${PROJECT_NAME}.pot"
SRC_DIR="src"

# Colores para output
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
RED='\033[0;31m'
NC='\033[0m' # No Color

# Función para imprimir mensajes
info() {
    echo -e "${GREEN}[INFO]${NC} $1"
}

warning() {
    echo -e "${YELLOW}[WARNING]${NC} $1"
}

error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

# Función: Extraer textos traducibles
extract_messages() {
    info "Extrayendo textos traducibles del código fuente..."
    
    # Buscar todos los archivos .cpp y .hpp
    find "$SRC_DIR" -type f \( -name "*.cpp" -o -name "*.hpp" \) > /tmp/source_files.txt
    
    xgettext \
        --keyword=_ \
        --keyword=N_ \
        --keyword=C_:1c,2 \
        --language=C++ \
        --from-code=UTF-8 \
        --package-name="Trampas y Truenos" \
        --package-version="1.2.0" \
        --msgid-bugs-address="nc25@alu.ua.es" \
        --copyright-holder="Naoufal Charafat" \
        --output="$POT_FILE" \
        --add-comments=TRANSLATORS: \
        --files-from=/tmp/source_files.txt
    
    if [ -f "$POT_FILE" ]; then
        info "✓ Plantilla generada: $POT_FILE"
        info "  Total de mensajes extraídos: $(grep -c '^msgid' $POT_FILE)"
    else
        error "No se pudo generar el archivo .pot"
        exit 1
    fi
}

# Función: Actualizar traducciones existentes
update_translations() {
    info "Actualizando archivos de traducción existentes..."
    
    if [ ! -f "$POT_FILE" ]; then
        error "No existe el archivo $POT_FILE. Ejecuta primero: $0 extract"
        exit 1
    fi
    
    # Buscar todos los archivos .po
    find locale -name "*.po" | while read po_file; do
        info "Actualizando: $po_file"
        msgmerge --update --backup=none "$po_file" "$POT_FILE"
        info "✓ Actualizado: $po_file"
    done
}

# Función: Compilar traducciones
compile_translations() {
    info "Compilando archivos .po a .mo..."
    
    compiled_count=0
    
    find locale -name "*.po" | while read po_file; do
        mo_file="${po_file%.po}.mo"
        info "Compilando: $po_file → $mo_file"
        
        msgfmt -o "$mo_file" "$po_file"
        
        if [ -f "$mo_file" ]; then
            info "✓ Compilado: $mo_file"
            compiled_count=$((compiled_count + 1))
        else
            error "Error compilando: $po_file"
        fi
    done
    
    info "Total de archivos compilados: $compiled_count"
}

# Función: Crear nueva traducción
create_new_translation() {
    locale=$1
    
    if [ -z "$locale" ]; then
        error "Debes especificar un locale. Ejemplo: $0 new fr_FR"
        exit 1
    fi
    
    if [ ! -f "$POT_FILE" ]; then
        error "No existe el archivo $POT_FILE. Ejecuta primero: $0 extract"
        exit 1
    fi
    
    po_dir="locale/$locale/LC_MESSAGES"
    po_file="$po_dir/${PROJECT_NAME}.po"
    
    if [ -f "$po_file" ]; then
        warning "Ya existe la traducción para $locale: $po_file"
        read -p "¿Deseas sobrescribirla? (s/N): " confirm
        if [ "$confirm" != "s" ] && [ "$confirm" != "S" ]; then
            info "Operación cancelada"
            exit 0
        fi
    fi
    
    mkdir -p "$po_dir"
    
    info "Creando nueva traducción para: $locale"
    msginit \
        --input="$POT_FILE" \
        --output-file="$po_file" \
        --locale="$locale" \
        --no-translator
    
    if [ -f "$po_file" ]; then
        info "✓ Creada nueva traducción: $po_file"
        info ""
        info "Siguiente paso: Edita $po_file y añade las traducciones"
        info "Luego ejecuta: $0 compile"
    else
        error "Error creando la traducción"
        exit 1
    fi
}

# Función: Validar archivos .po
validate_translations() {
    info "Validando archivos de traducción..."
    
    errors=0
    
    find locale -name "*.po" | while read po_file; do
        info "Validando: $po_file"
        
        if msgfmt -c -o /dev/null "$po_file" 2>&1; then
            info "✓ $po_file es válido"
        else
            error "✗ Errores en $po_file"
            errors=$((errors + 1))
        fi
    done
    
    if [ $errors -eq 0 ]; then
        info "✓ Todas las traducciones son válidas"
    else
        error "Se encontraron errores en $errors archivo(s)"
        exit 1
    fi
}

# Función: Mostrar ayuda
show_help() {
    cat << EOF
Uso: $0 [opción]

Opciones:
  extract      - Extraer textos del código fuente a trampastruenos.pot
  update       - Actualizar archivos .po con nuevos textos
  compile      - Compilar archivos .po a .mo
  new <locale> - Crear nueva traducción (ej: new fr_FR)
  all          - Ejecutar extract, update y compile
  validate     - Validar sintaxis de archivos .po
  help         - Mostrar esta ayuda

Ejemplos:
  $0 extract              # Extraer textos del código
  $0 new de_DE            # Crear traducción al alemán
  $0 update               # Actualizar traducciones existentes
  $0 compile              # Compilar traducciones  
  $0 all                  # Proceso completo
  $0 validate             # Verificar archivos .po

Flujo de trabajo típico:
  1. Modifica código y añade/cambia textos con _("...")
  2. Ejecuta: $0 extract
  3. Ejecuta: $0 update
  4. Edita manualmente los archivos .po
  5. Ejecuta: $0 compile
EOF
}

# Main
case "${1:-help}" in
    extract)
        extract_messages
        ;;
    update)
        update_translations
        ;;
    compile)
        compile_translations
        ;;
    new)
        create_new_translation "$2"
        ;;
    all)
        extract_messages
        update_translations
        compile_translations
        info "✓ Proceso completo terminado"
        ;;
    validate)
        validate_translations
        ;;
    help|--help|-h)
        show_help
        ;;
    *)
        error "Opción no reconocida: $1"
        echo ""
        show_help
        exit 1
        ;;
esac
