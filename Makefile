# Compilador y flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
LDFLAGS = -lraylib -lgdi32 -lwinmm -lm

# Directorios
SRC_DIR = interfaz-c/src
BIN_DIR = interfaz-c/bin
TARGET = $(BIN_DIR)/main.exe
SOURCES = $(SRC_DIR)/main.c

# Regla por defecto - debe ser la primera regla
all: $(TARGET)

# Regla de compilación principal
$(TARGET): $(SOURCES)
	@echo "=== Compilando proyecto DK ==="
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCES) $(LDFLAGS)
	@echo "✅ Compilado: $(TARGET)"

# Ejecutar el programa
run: $(TARGET)
	@echo "=== Ejecutando ==="
	./$(TARGET)

# Compilar en modo release
release: CFLAGS = -O2 -s -std=c99
release: $(TARGET)
	@echo "✅ Compilado en modo release: $(TARGET)"

# Limpiar archivos compilados
clean:
	@echo "=== Limpiando ==="
	rm -f $(TARGET)
	@echo "✅ Limpieza completada"

# Ayuda
help:
	@echo "Targets disponibles:"
	@echo "  make all     - Compilar el programa (default)"
	@echo "  make run     - Compilar y ejecutar"
	@echo "  make release - Compilar en modo release"
	@echo "  make clean   - Limpiar archivos compilados"
	@echo "  make help    - Mostrar esta ayuda"

# Hacer que 'all' sea el target por defecto
.PHONY: all run release clean help