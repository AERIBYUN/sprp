CC = gcc
CFLAGS = -Iinclude -Wall -Wextra -std=c11

# Detectar Sistema Operativo
ifeq ($(OS), Windows_NT)
    MKDIR = if not exist build mkdir build
    RM = del /Q /S
    OUT = build/app.exe
else
    MKDIR = mkdir -p build
    RM = rm -rf
    OUT = build/app
endif

# Encuentra todos los .c en src
SRC = $(shell find src -name "*.c")

# Genera los nombres de los .o dentro de build/
OBJ = $(patsubst src/%.c, build/%.o, $(SRC))

all: $(OUT)

$(OUT): $(OBJ)
	@$(MKDIR)
	$(CC) $(OBJ) -o $(OUT)

# Regla para compilar .c -> .o enviándolos a build/
build/%.o: src/%.c
	@$(MKDIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) build
	@echo "Limpieza completada."

run: all
	./$(OUT)
