# Makefile para Trampas & Truenos
# Juego desarrollado en C++17 con arquitectura ECS y Raylib

# ==================== VARIABLES ====================

# Compilador y flags
CXX_BASE = g++
# Usar ccache si está disponible y la variable USE_CCACHE está habilitada
ifeq ($(USE_CCACHE),1)
    CXX = ccache $(CXX_BASE)
else
    CXX = $(CXX_BASE)
endif
# Flags de compilación: -MMD -MP generan archivos de dependencias automáticos
CXXFLAGS = -std=c++17 -Wall -Wextra -g -MMD -MP

# Directorios
SRC_DIR = src
OBJ_DIR = obj
VENDOR_DIR = vendor

# Raylib vendored
RAYLIB_LIB = $(VENDOR_DIR)/lib/libraylib.a

# Includes y librerías
INCLUDES = -I$(SRC_DIR) -I$(VENDOR_DIR)/include
LIBS = -L$(VENDOR_DIR)/lib -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

# Buscar automáticamente todos los archivos .cpp en src/ y subdirectorios
SRC_FILES := $(shell find $(SRC_DIR) -name "*.cpp" -type f 2>/dev/null || echo "")

# Generar lista de archivos objeto (.o) automáticamente
# Excluir archivos de test del ejecutable principal
MAIN_SRC_FILES := $(filter-out $(SRC_DIR)/test_%.cpp $(SRC_DIR)/main_test.cpp, $(SRC_FILES))
OBJ_FILES := $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(MAIN_SRC_FILES))

# Archivos de dependencias generados automáticamente por -MMD
DEP_FILES := $(OBJ_FILES:.o=.d)

# Ejecutable final
TARGET = $(OBJ_DIR)/game

# Variables de instalación (para empaquetado Debian)
APP_NAME = trampastruenos
PREFIX ?= /usr/local
DESTDIR ?=
# Juegos deben instalarse en /usr/games según Debian Policy (FHS)
BINDIR = $(PREFIX)/games
DATADIR = $(PREFIX)/share/$(APP_NAME)
DOCDIR = $(PREFIX)/share/doc/$(APP_NAME)

# ==================== REGLAS ====================

# Deshabilitar reglas implícitas de Make para evitar errores con archivos vacíos
.SUFFIXES:

# Regla por defecto
all: $(TARGET)

# Regla para compilar el ejecutable
$(TARGET): $(OBJ_FILES)
ifneq ($(strip $(OBJ_FILES)),)
	@echo "🔗 Enlazando ejecutable..."
	$(CXX) $(OBJ_FILES) $(LIBS) -o $(TARGET)
	@echo "✅ Compilación exitosa: $(TARGET)"
else
	@echo "❌ Error: No hay archivos .cpp para compilar"
	@echo "   Verifica que el directorio $(SRC_DIR)/ contiene archivos fuente"
	@exit 1
endif

# Regla genérica para compilar archivos objeto
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@echo "⚙️  Compilando $<..."
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Regla para limpiar archivos generados
clean:
	@echo "🧹 Limpiando archivos generados..."
	@rm -rf $(OBJ_DIR)
	@rm -rf build
	@echo "✅ Limpieza completada"

# Regla para ejecutar el juego después de compilar
run: $(TARGET)
	@echo "🎮 Ejecutando Trampas & Truenos..."
	@echo "────────────────────────────────────────"
	@./$(TARGET)

# Regla para mostrar información de ayuda
help:
	@echo "🎮 Trampas & Truenos - Sistema de Construcción"
	@echo ""
	@echo "Objetivos disponibles:"
	@echo "  make all          - Compilar el proyecto"
	@echo "  make clean        - Limpiar archivos generados"
	@echo "  make run          - Compilar y ejecutar el juego"
	@echo "  make install      - Instalar el juego en el sistema"
	@echo "  make uninstall    - Desinstalar el juego del sistema"
	@echo "  make dist         - Generar paquete .deb"
	@echo "  make help         - Mostrar esta ayuda"
	@echo "  make debug        - Información de archivos y configuración"
	@echo ""
	@echo "Optimización con ccache:"
	@echo "  make ccache-info  - Mostrar estadísticas de ccache"
	@echo "  make ccache-clear - Limpiar caché de ccache"
	@echo "  make ccache-reset - Reiniciar estadísticas de ccache"
	@echo ""
	@echo "Variables de instalación:"
	@echo "  PREFIX=$(PREFIX)   - Prefijo de instalación (default: /usr/local)"
	@echo "  DESTDIR=           - Directorio de staging para empaquetado"
	@echo "  APP_NAME=$(APP_NAME)  - Nombre del ejecutable"
	@echo ""
	@echo "Ejemplos:"
	@echo "  make install PREFIX=/usr/local  - Instalación manual en /usr/local"
	@echo "  make install DESTDIR=/tmp/pkg PREFIX=/usr - Staging para empaquetado"
	@echo "  make USE_CCACHE=1 -j4           - Compilación paralela con ccache"

# Regla para debugging - mostrar archivos detectados
debug:
	@echo "🔍 Información de archivos detectados:"
	@echo ""
	@echo "Directorio fuente: $(SRC_DIR)"
	@echo "Directorio objetos: $(OBJ_DIR)"
	@echo ""
	@echo "Archivos .cpp encontrados:"
	@$(foreach file,$(SRC_FILES),echo "  $(file)";)
	@echo ""
	@echo "Archivos .cpp principales (sin tests):"
	@$(foreach file,$(MAIN_SRC_FILES),echo "  $(file)";)
	@echo ""
	@echo "Archivos .o que se generarán:"
	@$(foreach file,$(OBJ_FILES),echo "  $(file)";)
	@echo ""
	@echo "Directorios que se crearán en obj/:"
	@$(foreach dir,$(OBJ_DIRS),echo "  $(dir)";)

# Regla para mostrar información y estadísticas de ccache
ccache-info:
ifeq ($(USE_CCACHE),1)
	@echo "🔧 Estado de ccache:"
	@echo "Compilador activo: $(CXX)"
	@echo ""
	@ccache --version | head -1
	@echo ""
	@echo "📊 Estadísticas de ccache:"
	@ccache -s
else
	@echo "⚠️  ccache no está activado"
	@echo "💡 Para activarlo: make USE_CCACHE=1"
	@echo ""
	@echo "🔧 ccache disponible:"
	@ccache --version | head -1 2>/dev/null || echo "❌ ccache no está instalado"
endif

# Regla para limpiar el cache de ccache
ccache-clear:
	@echo "🧹 Limpiando cache de ccache..."
	@ccache -C
	@echo "✅ Cache de ccache limpiado"

# Regla para resetear estadísticas de ccache
ccache-reset:
	@echo "📊 Reseteando estadísticas de ccache..."
	@ccache -z
	@echo "✅ Estadísticas de ccache reseteadas"

# ==================== INSTALACIÓN ====================

# Regla para instalar el juego (soporte DESTDIR para empaquetado)
install: $(TARGET)
	@echo "📦 Instalando Trampas & Truenos..."
	@echo "   DESTDIR: $(DESTDIR)"
	@echo "   PREFIX: $(PREFIX)"
	@echo "   APP_NAME: $(APP_NAME)"
	@echo ""
	
	# Instalar ejecutable (renombrar obj/game -> trampastruenos)
	@echo "🎮 Instalando ejecutable en $(DESTDIR)$(BINDIR)/"
	install -D -m 0755 $(TARGET) $(DESTDIR)$(BINDIR)/$(APP_NAME)
	
	# Instalar assets (sprites)
	@echo "🎨 Instalando assets en $(DESTDIR)$(DATADIR)/"
	install -d $(DESTDIR)$(DATADIR)/assets/sprites
	install -D -m 0644 assets/sprites/*.png $(DESTDIR)$(DATADIR)/assets/sprites/ 2>/dev/null || true
	
	# Instalar documentación
	@echo "📚 Instalando documentación en $(DESTDIR)$(DOCDIR)/"
	install -d $(DESTDIR)$(DOCDIR)
	install -D -m 0644 README.md $(DESTDIR)$(DOCDIR)/README.md
	install -D -m 0644 INSTALL.md $(DESTDIR)$(DOCDIR)/INSTALL.md
	install -D -m 0644 PACKAGING.md $(DESTDIR)$(DOCDIR)/PACKAGING.md
	install -D -m 0644 LICENSE $(DESTDIR)$(DOCDIR)/copyright
	
	@echo ""
	@echo "✅ Instalación completada en $(DESTDIR)$(PREFIX)"
	@echo ""
	@echo "Archivos instalados:"
	@echo "  - Ejecutable: $(DESTDIR)$(BINDIR)/$(APP_NAME)"
	@echo "  - Assets: $(DESTDIR)$(DATADIR)/assets/"
	@echo "  - Docs: $(DESTDIR)$(DOCDIR)/"

# Regla para desinstalar
uninstall:
	@echo "🗑️  Desinstalando Trampas & Truenos..."
	rm -f $(DESTDIR)$(BINDIR)/$(APP_NAME)
	rm -rf $(DESTDIR)$(DATADIR)
	rm -rf $(DESTDIR)$(DOCDIR)
	@echo "✅ Desinstalación completada"

# Regla para generar paquete .deb
dist: clean
	@echo "📦 Generando paquete .deb..."
	@if [ ! -d "debian" ]; then \
		echo "❌ Error: Directorio debian/ no encontrado"; \
		echo "   El directorio debian/ ya debe estar configurado"; \
		exit 1; \
	fi
	@echo "Ejecutando debuild..."
	debuild -us -uc -b
	@echo ""
	@echo "✅ Paquete .deb generado en directorio padre"
	@echo "Ver: ls -lh ../trampastruenos_*.deb"

# Reglas que no corresponden a archivos
.PHONY: all clean run help debug ccache-info ccache-clear ccache-reset install uninstall dist

# Incluir archivos de dependencias generados automáticamente
# El guión (-) ignora errores si los archivos .d no existen aún (primera compilación)
ifneq ($(strip $(DEP_FILES)),)
-include $(DEP_FILES)
endif
