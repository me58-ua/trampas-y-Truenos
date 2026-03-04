#!/bin/bash

# Script para probar compilación paralela con diferentes valores de -jN
# Issue #44: Sub-tarea 3 - Experimentar con compilación paralela

# Colores para output
GREEN='\033[0;32m'
BLUE='\033[0;34m'
YELLOW='\033[1;33m'
RED='\033[0;31m'
NC='\033[0m' # No Color

echo -e "${BLUE}╔═══════════════════════════════════════════════════════════╗${NC}"
echo -e "${BLUE}║  🧪 Pruebas de Compilación Paralela - Trampas & Truenos  ║${NC}"
echo -e "${BLUE}╚═══════════════════════════════════════════════════════════╝${NC}"
echo ""

# Archivo para guardar resultados
RESULTS_FILE="parallel_compilation_results.txt"
echo "# Resultados de Pruebas de Compilación Paralela" > $RESULTS_FILE
echo "# Fecha: $(date)" >> $RESULTS_FILE
echo "# Sistema: $(uname -a)" >> $RESULTS_FILE
echo "# CPU info:" >> $RESULTS_FILE
grep "model name\|cpu cores\|processor" /proc/cpuinfo | head -6 >> $RESULTS_FILE
echo "" >> $RESULTS_FILE

# Array con los valores de -j a probar
J_VALUES=("" "2" "4" "8" "16" "32")
J_LABELS=("secuencial" "-j2" "-j4" "-j8" "-j16" "-j32")
REPETICIONES=3

# Función para ejecutar una prueba individual
run_test() {
    local j_value="$1"
    local label="$2"
    local iteration="$3"
    
    echo -e "${YELLOW}→ Ejecutando $label (iteración $iteration/3)...${NC}"
    
    # Limpiar COMPLETAMENTE antes de cada prueba
    echo -e "   🧹 Limpiando archivos..."
    make clean > /dev/null 2>&1
    
    # Verificar que la limpieza fue exitosa
    if [ -d "obj" ]; then
        rm -rf obj/
    fi
    if [ -d "build" ]; then
        rm -rf build/
    fi
    
    # Pequeña pausa para asegurar que el sistema de archivos se actualice
    sleep 0.5
    
    echo -e "   ⚙️  Compilando..."
    
    # Ejecutar compilación con time y capturar output
    if [ "$j_value" = "" ]; then
        COMPILE_OUTPUT=$(/usr/bin/time -f "TIEMPO_REAL:%e TIEMPO_USER:%U TIEMPO_SYS:%S" make 2>&1)
    else
        COMPILE_OUTPUT=$(/usr/bin/time -f "TIEMPO_REAL:%e TIEMPO_USER:%U TIEMPO_SYS:%S" make -j$j_value 2>&1)
    fi
    
    # Verificar que la compilación fue exitosa
    if [ $? -ne 0 ]; then
        echo -e "${RED}   ❌ Error en compilación $label iteración $iteration${NC}"
        echo "$COMPILE_OUTPUT" | tail -20
        return 1
    fi
    
    # Extraer línea con tiempos del output
    TIME_LINE=$(echo "$COMPILE_OUTPUT" | grep "TIEMPO_REAL:" | tail -1)
    
    # Extraer tiempos individuales
    REAL_TIME=$(echo $TIME_LINE | grep -o 'TIEMPO_REAL:[0-9.]*' | cut -d: -f2)
    USER_TIME=$(echo $TIME_LINE | grep -o 'TIEMPO_USER:[0-9.]*' | cut -d: -f2)
    SYS_TIME=$(echo $TIME_LINE | grep -o 'TIEMPO_SYS:[0-9.]*' | cut -d: -f2)
    
    # Validar que obtuvimos tiempos válidos
    if [ -z "$REAL_TIME" ] || [ -z "$USER_TIME" ] || [ -z "$SYS_TIME" ]; then
        echo -e "${RED}   ❌ Error extrayendo tiempos de: $TIME_LINE${NC}"
        return 1
    fi
    
    echo "$label,$iteration,$REAL_TIME,$USER_TIME,$SYS_TIME" >> $RESULTS_FILE
    echo -e "   ✅ Tiempo real: ${GREEN}${REAL_TIME}s${NC}, Usuario: ${USER_TIME}s, Sistema: ${SYS_TIME}s"
}

# Función para calcular promedio
calculate_average() {
    local label="$1"
    echo -e "${BLUE}📊 Calculando promedios para $label...${NC}"
    
    # Extraer tiempos para este label
    local real_times=($(grep "^$label," $RESULTS_FILE | cut -d, -f3))
    local user_times=($(grep "^$label," $RESULTS_FILE | cut -d, -f4))
    local sys_times=($(grep "^$label," $RESULTS_FILE | cut -d, -f5))
    
    # Calcular promedios usando bc
    local avg_real=$(echo "scale=3; (${real_times[0]} + ${real_times[1]} + ${real_times[2]}) / 3" | bc)
    local avg_user=$(echo "scale=3; (${user_times[0]} + ${user_times[1]} + ${user_times[2]}) / 3" | bc)
    local avg_sys=$(echo "scale=3; (${sys_times[0]} + ${sys_times[1]} + ${sys_times[2]}) / 3" | bc)
    
    echo "$label,PROMEDIO,$avg_real,$avg_user,$avg_sys" >> $RESULTS_FILE
    
    echo -e "   ${GREEN}Promedio - Real: ${avg_real}s, Usuario: ${avg_user}s, Sistema: ${avg_sys}s${NC}"
    echo ""
}

# Verificar que el sistema tiene bc para cálculos
if ! command -v bc &> /dev/null; then
    echo -e "${RED}Error: 'bc' no está instalado. Instalando...${NC}"
    sudo apt-get update > /dev/null 2>&1
    sudo apt-get install -y bc > /dev/null 2>&1
fi

# Encabezado del archivo de resultados
echo "# Formato: Label,Iteracion,TiempoReal,TiempoUsuario,TiempoSistema" >> $RESULTS_FILE
echo "" >> $RESULTS_FILE

# Ejecutar todas las pruebas
for i in "${!J_VALUES[@]}"; do
    j_value="${J_VALUES[i]}"
    label="${J_LABELS[i]}"
    
    echo -e "${BLUE}🔄 Probando compilación $label${NC}"
    
    # Ejecutar 3 iteraciones para cada valor de j
    for iteration in {1..3}; do
        run_test "$j_value" "$label" "$iteration"
        sleep 1  # Pequeña pausa entre iteraciones
    done
    
    # Calcular y mostrar promedio
    calculate_average "$label"
done

echo -e "${GREEN}✅ Todas las pruebas completadas!${NC}"
echo -e "${YELLOW}📄 Resultados guardados en: $RESULTS_FILE${NC}"
echo ""

# Generar tabla de resultados
echo -e "${BLUE}📋 Generando tabla de resultados...${NC}"

# Crear archivo de tabla
TABLE_FILE="compilation_times_table.md"
echo "# Resultados de Pruebas de Compilación Paralela" > $TABLE_FILE
echo "" >> $TABLE_FILE
echo "**Fecha:** $(date)" >> $TABLE_FILE
echo "**Sistema:** $(uname -o) $(uname -m)" >> $TABLE_FILE
echo "**CPU:** $(grep 'model name' /proc/cpuinfo | head -1 | cut -d: -f2 | xargs)" >> $TABLE_FILE
echo "**Cores:** $(grep 'cpu cores' /proc/cpuinfo | head -1 | cut -d: -f2 | xargs)" >> $TABLE_FILE
echo "" >> $TABLE_FILE
echo "## Tabla de Tiempos de Compilación" >> $TABLE_FILE
echo "" >> $TABLE_FILE
echo "| Valor -jN | Tiempo Real (s) | Tiempo Usuario (s) | Tiempo Sistema (s) | Mejora (%) |" >> $TABLE_FILE
echo "|-----------|-----------------|--------------------|--------------------|------------|" >> $TABLE_FILE

# Obtener tiempo base (secuencial) para calcular mejoras
baseline_real=$(grep "^secuencial,PROMEDIO," $RESULTS_FILE | cut -d, -f3)

# Generar filas de la tabla
for label in "${J_LABELS[@]}"; do
    line=$(grep "^$label,PROMEDIO," $RESULTS_FILE)
    if [ ! -z "$line" ]; then
        real_time=$(echo $line | cut -d, -f3)
        user_time=$(echo $line | cut -d, -f4)
        sys_time=$(echo $line | cut -d, -f5)
        
        # Calcular mejora porcentual
        if [ "$label" = "secuencial" ]; then
            improvement="0.0"
        else
            improvement=$(echo "scale=1; (($baseline_real - $real_time) / $baseline_real) * 100" | bc)
        fi
        
        echo "| $label | $real_time | $user_time | $sys_time | ${improvement}% |" >> $TABLE_FILE
    fi
done

echo "" >> $TABLE_FILE
echo "## Análisis de Resultados" >> $TABLE_FILE
echo "" >> $TABLE_FILE
echo "- **Tiempo Real:** Tiempo total transcurrido (wall clock time)" >> $TABLE_FILE
echo "- **Tiempo Usuario:** Tiempo de CPU gastado en modo usuario" >> $TABLE_FILE
echo "- **Tiempo Sistema:** Tiempo de CPU gastado en llamadas al sistema" >> $TABLE_FILE
echo "- **Mejora:** Porcentaje de reducción del tiempo real respecto a compilación secuencial" >> $TABLE_FILE

echo -e "${GREEN}✅ Tabla de resultados generada: $TABLE_FILE${NC}"
echo ""
echo -e "${YELLOW}🔍 Para ver los resultados:${NC}"
echo -e "   cat $TABLE_FILE"
echo -e "   cat $RESULTS_FILE"