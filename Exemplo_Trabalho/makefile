# ==============================================================================
# CONFIGURAÇÕES DO COMPILADOR
# ==============================================================================
CC = gcc
ASM = nasm

# Flags do C: Compila em 32 bits, mostra todos os avisos, inclui a pasta inc/
CFLAGS = -m32 -Wall -Wextra -g -I./inc

# Flags do ASM: Formato ELF 32 bits, debug, inclui a pasta inc/
ASMFLAGS = -f elf32 -g -I./inc/

# Flags do Linker (montagem final)
LDFLAGS = -m32

# ==============================================================================
# DIRETÓRIOS
# ==============================================================================
SRC_DIR = src
INC_DIR = inc
OBJ_DIR = obj
BIN_DIR = bin

# Nome do executável final
TARGET = $(BIN_DIR)/sistema_biblioteca

# ==============================================================================
# BUSCA DE ARQUIVOS (A Mágica)
# ==============================================================================
# Encontra todos os .c e .asm dentro da pasta src/
C_SRCS = $(wildcard $(SRC_DIR)/*.c)
ASM_SRCS = $(wildcard $(SRC_DIR)/*.asm)

# Transforma os nomes de src/arquivo.c para obj/arquivo.o
C_OBJS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(C_SRCS))
ASM_OBJS = $(patsubst $(SRC_DIR)/%.asm, $(OBJ_DIR)/%.o, $(ASM_SRCS))

# ==============================================================================
# REGRAS DE COMPILAÇÃO
# ==============================================================================
# Regra principal (o que roda quando você digita apenas 'make')
all: $(TARGET)

# Como montar o executável final juntando tudo
$(TARGET): $(C_OBJS) $(ASM_OBJS)
	@mkdir -p $(BIN_DIR)
	@echo "Linkando o executavel..."
	$(CC) $(LDFLAGS) $^ -o $@
	@echo "Build completo! Sucesso."

# Como compilar os arquivos .c em .o
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	@echo "Compilando C: $<"
	$(CC) $(CFLAGS) -c $< -o $@

# Como compilar os arquivos .asm em .o
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.asm
	@mkdir -p $(OBJ_DIR)
	@echo "Compilando ASM: $<"
	$(ASM) $(ASMFLAGS) $< -o $@

# ==============================================================================
# UTILITÁRIOS
# ==============================================================================
# Limpa os arquivos compilados (make clean)
clean:
	@echo "Limpando arquivos compilados..."
	rm -rf $(OBJ_DIR)/*.o $(BIN_DIR)/*

# Compila e já executa o programa na sequência (make run)
run: all
	@echo "Iniciando o sistema...\