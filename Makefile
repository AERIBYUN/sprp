CC = gcc
CFLAGS = -Iinclude -Wall -Wextra -std=c11

# Encuentra todos los .c dentro de src (incluye subcarpetas)
SRC = $(shell find src -name "*.c")

# Convierte .c → .o
OBJ = $(SRC:.c=.o)

# Ejecutable
OUT = build/app

all: $(OUT)

$(OUT): $(OBJ)
	@mkdir -p build
	$(CC) $(OBJ) -o $(OUT)

# Regla para compilar .c → .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ) build

run: all
	./$(OUT)
