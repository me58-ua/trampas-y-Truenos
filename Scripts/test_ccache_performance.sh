#!/bin/bash

# Script para medir el rendimiento de ccache
# Issue #45: Sub-tarea 4 - Integrar ccache en el Makefile

# Colores para output
GREEN='\033[0;32m'
BLUE='\033[0;34m'
YELLOW='\033[1;33m'
RED='\033[0;31m'
NC='\033[0m' # No Color

echo -e "${BLUE}╔════════════════════════════════════════════════╗${NC}"
echo -e "${BLUE}║  🚀 Análisis de Rendimiento con ccache        ║${NC}"
echo -e "${BLUE}║    Trampas & Truenos - Issue #45              ║${NC}"
echo -e "${BLUE}╚════════════════════════════════════════════════╝${NC}"
echo ""

# Archivo para guardar resultados
RESULTS_FILE="ccache_performance_results.txt"
echo "# Resultados de Análisis de Rendimiento con ccache" > $RESULTS_FILE
echo "# Fecha: $(date)" >> $RESULTS_FILE
echo "# Sistema: $(uname -a)" >> $RESULTS_FILE
echo "# ccache versión: $(ccache --version | head -1)" >> $RESULTS_FILE
echo "" >> $RESULTS_FILE

# Función para medir tiempo de compilación
measure_compilation() {
    local description="$1"
    local use_ccache="$2"
    local clean_cache="$3"
    
    echo -e "${YELLOW}🔄 $description${NC}"
    
    # Limpiar cache si se solicita
    if [ "$clean_cache" = "true" ]; then
        echo "   🧹 Limpiando cache de ccache..."
        ccache -C > /dev/null 2>&1
        ccache -z > /dev/null 2>&1
    fi
    
    # Limpiar proyecto
    echo "   🧹 Limpiando proyecto..."
    make clean > /dev/null 2>&1
    
    # Pequeña pausa
    sleep 1
    
    # Compilar y medir tiempo
    echo "   ⚙️  Compilando..."
    if [ "$use_ccache" = "true" ]; then
        TIME_OUTPUT=$(/usr/bin/time -f "REAL:%e USER:%U SYS:%S" make USE_CCACHE=1 2>&1)
        COMPILE_STATUS=$?
    else
        TIME_OUTPUT=$(/usr/bin/time -f "REAL:%e USER:%U SYS:%S" make 2>&1)
        COMPILE_STATUS=$?
    fi
    
    # Verificar compilación exitosa
    if [ $COMPILE_STATUS -ne 0 ]; then
        echo -e "${RED}   ❌ Error en compilación${NC}"
        return 1
    fi
    
    # Extraer tiempos
    TIME_LINE=$(echo "$TIME_OUTPUT" | grep "REAL:" | tail -1)
    REAL_TIME=$(echo $TIME_LINE | grep -o 'REAL:[0-9.]*' | cut -d: -f2)
    USER_TIME=$(echo $TIME_LINE | grep -o 'USER:[0-9.]*' | cut -d: -f2)
    SYS_TIME=$(echo $TIME_LINE | grep -o 'SYS:[0-9.]*' | cut -d: -f2)
    
    echo -e "   ✅ Tiempo real: ${GREEN}${REAL_TIME}s${NC}, Usuario: ${USER_TIME}s, Sistema: ${SYS_TIME}s"
    
    # Guardar resultado
    echo "$description,$REAL_TIME,$USER_TIME,$SYS_TIME" >> $RESULTS_FILE
    
    # Si se usó ccache, mostrar estadísticas
    if [ "$use_ccache" = "true" ]; then
        echo "" >> $RESULTS_FILE
        echo "# Estadísticas de ccache después de: $description" >> $RESULTS_FILE
        ccache -s >> $RESULTS_FILE
        echo "" >> $RESULTS_FILE
        
        echo "   📊 Estadísticas de ccache:"
        ccache -s | grep -E "(cache hit|cache miss|cache hit rate)" | sed 's/^/     /'
    fi
    
    echo ""
}

# === MEDICIONES ===

echo -e "${BLUE}📋 Plan de mediciones:${NC}"
echo "1. Sin ccache (baseline)"
echo "2. Con ccache (primera compilación - cache miss)"
echo "3. Con ccache (segunda compilación - cache hit)"
echo ""

# Medición 1: Sin ccache
measure_compilation "Sin ccache (baseline)" "false" "false"

# Medición 2: Con ccache - Primera vez (cache miss)
measure_compilation "Con ccache - Primera compilación" "true" "true"

# Medición 3: Con ccache - Segunda vez (cache hit)
measure_compilation "Con ccache - Segunda compilación (desde cache)" "true" "false"

# === ANÁLISIS DE RESULTADOS ===

echo -e "${BLUE}📊 Generando tabla de resultados...${NC}"

# Crear archivo de tabla
TABLE_FILE="ccache_performance_table.md"
echo "# Análisis de Rendimiento con ccache" > $TABLE_FILE
echo "" >> $TABLE_FILE
echo "**Fecha:** $(date)" >> $TABLE_FILE
echo "**Sistema:** $(uname -o) $(uname -m)" >> $TABLE_FILE
echo "**ccache:** $(ccache --version | head -1)" >> $TABLE_FILE
echo "" >> $TABLE_FILE

echo "## Comparación de Tiempos de Compilación" >> $TABLE_FILE
echo "" >> $TABLE_FILE
echo "| Configuración | Tiempo Real (s) | Tiempo Usuario (s) | Tiempo Sistema (s) | Mejora (%) |" >> $TABLE_FILE
echo "|---------------|-----------------|--------------------|--------------------|------------|" >> $TABLE_FILE

# Leer resultados y calcular mejoras
baseline_time=""
while IFS=',' read -r description real_time user_time sys_time; do
    if [[ $description =~ "Sin ccache" ]]; then
        baseline_time="$real_time"
        improvement="0.0"
    else
        if [ ! -z "$baseline_time" ] && [ ! -z "$real_time" ]; then
            improvement=$(echo "scale=1; (($baseline_time - $real_time) / $baseline_time) * 100" | bc 2>/dev/null || echo "N/A")
        else
            improvement="N/A"
        fi
    fi
    
    echo "| $description | $real_time | $user_time | $sys_time | ${improvement}% |" >> $TABLE_FILE
done < <(grep -v "^#" $RESULTS_FILE | grep -v "^$")

echo "" >> $TABLE_FILE
echo "## Análisis de Resultados" >> $TABLE_FILE
echo "" >> $TABLE_FILE
echo "- **Primera compilación con ccache:** Tiempo similar o ligeramente mayor que sin cache (overhead inicial)" >> $TABLE_FILE
echo "- **Segunda compilación con ccache:** Significativa mejora debido a cache hits" >> $TABLE_FILE
echo "- **Beneficio principal:** Compilaciones incrementales y cambio entre branches" >> $TABLE_FILE

echo -e "${GREEN}✅ Análisis completado!${NC}"
echo -e "${YELLOW}📄 Resultados guardados en:${NC}"
echo -e "   📊 Tabla: $TABLE_FILE"
echo -e "   📋 Datos: $RESULTS_FILE"
echo ""
echo -e "${BLUE}🔍 Para ver los resultados:${NC}"
echo -e "   cat $TABLE_FILE"
echo -e "   cat $RESULTS_FILE"