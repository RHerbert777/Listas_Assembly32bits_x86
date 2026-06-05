# ==========================================
# VARIÁVEIS DE COMPILAÇÃO
# ==========================================
CC = gcc

# Forçando 32-bits e indicando que os headers (.h) estão na própria pasta core
CFLAGS = -m32 -Wall -Isrc/core

# ==========================================
# MAPEAMENTO DE DIRETÓRIOS
# ==========================================
SRC_DIR = src/core
OBJ_DIR = obj
BIN_DIR = bin

# Nome do executável
TARGET = $(BIN_DIR)/sistema

# Busca automaticamente todos os .c apenas na pasta core
C_SRCS = $(wildcard $(SRC_DIR)/*.c)

# Converte os caminhos dos .c para gerar os .o na pasta obj
C_OBJS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(C_SRCS))

# ==========================================
# REGRAS DE BUILD
# ==========================================

all: $(TARGET)

# Linkagem final (Junta os .o do C e cria o executável)
$(TARGET): $(C_OBJS)
	$(CC) $(CFLAGS) -o $@ $^

# Regra para compilar cada arquivo .c em um .o
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# ==========================================
# LIMPEZA
# ==========================================
clean:
	rm -f $(OBJ_DIR)/*.o $(TARGET)