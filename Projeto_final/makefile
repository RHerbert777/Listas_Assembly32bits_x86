# ==============================================================================
# CONFIGURAÇÕES DE COMPILADORES E FLAGS
# ==============================================================================
CC = gcc
ASM = nasm

# -m32: Arquitetura 32 bits
# -g:   Habilita símbolos de debug (CRÍTICO para acharmos o SegFault)
# -Wall -Wextra: Avisos de compilação
# -I./inc: Ensina onde estão os arquivos .h
CFLAGS = -m32 -g -Wall -Wextra -I./inc

# -f elf32: Formato do Linux 32 bits
# -g: Habilita debug no Assembly
# -I./inc/: Ensina onde estão os arquivos .inc
ASMFLAGS = -f elf32 -g -I./inc/

LDFLAGS = -m32

# ==============================================================================
# DIRETÓRIOS DO PROJETO
# ==============================================================================
SRC_DIR = src
INC_DIR = inc
OBJ_DIR = obj
BIN_DIR = bin

# Nome do executável
TARGET = $(BIN_DIR)/sistema_biblioteca

# ==============================================================================
# MAPEAMENTO DE ARQUIVOS E RESOLUÇÃO DE COLISÕES
# ==============================================================================
# Pega todos os arquivos fonte
C_SRCS = $(wildcard $(SRC_DIR)/*.c)
ASM_SRCS = $(wildcard $(SRC_DIR)/*.asm)

# Gera os nomes dos objetos com sufixos diferentes para evitar colisão
# src/cadastrar.c   -> obj/cadastrar_c.o
# src/cadastrar.asm -> obj/cadastrar_asm.o
C_OBJS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%_c.o, $(C_SRCS))
ASM_OBJS = $(patsubst $(SRC_DIR)/%.asm, $(OBJ_DIR)/%_asm.o, $(ASM_SRCS))

# ==============================================================================
# REGRAS DE COMPILAÇÃO
# ==============================================================================
all: $(TARGET)

# Linkagem final
$(TARGET): $(C_OBJS) $(ASM_OBJS)
	@mkdir -p $(BIN_DIR)
	@echo "[LINKER] Juntando modulos em $@"
	$(CC) $(LDFLAGS) $^ -o $@
	@echo "Build concluido com sucesso!"

# Regra para compilar o C
$(OBJ_DIR)/%_c.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	@echo "[GCC] Compilando $<"
	$(CC) $(CFLAGS) -c $< -o $@

# Regra para compilar o Assembly
$(OBJ_DIR)/%_asm.o: $(SRC_DIR)/%.asm
	@mkdir -p $(OBJ_DIR)
	@echo "[NASM] Compilando $<"
	$(ASM) $(ASMFLAGS) $< -o $@

# ==============================================================================
# COMANDOS AUXILIARES
# ==============================================================================
clean:
	@echo "Limpando diretorios obj/ e bin/..."
	rm -rf $(OBJ_DIR)/*.o $(BIN_DIR)/*

run: all
	@echo "Iniciando sistema...\n"
	@./$(TARGET)

.PHONY: all clean run