# ==========================================
# VARIÁVEIS DE COMPILAÇÃO
# ==========================================
CC = gcc
AS = nasm

# -no-pie resolve o aviso de segurança do Ubuntu
# -Isrc/core permite que o C ache os headers que você colocou lá dentro
CFLAGS = -m32 -Wall -no-pie -Isrc/inc -Isrc/core
ASFLAGS = -f elf32

# ==========================================
# MAPEAMENTO DE DIRETÓRIOS E ALVO
# ==========================================
TARGET = bin/sistema_biblioteca

# Lista EXPLÍCITA de objetos. Zero mágica, 100% de controle.
OBJS = obj/main.o \
       obj/scan.o \
       obj/read.o \
       obj/Cadastro_c.o \
       obj/Arquivo_asm.o \
       obj/Cadastro_asm.o \
       obj/Listar_dados_asm.o

# ==========================================
# REGRAS DE BUILD
# ==========================================

all: $(TARGET)

# Linkagem Final
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

# --- Regras de compilação do C ---
obj/main.o: src/core/main.c
	$(CC) $(CFLAGS) -c $< -o $@

obj/scan.o: src/core/scan.c
	$(CC) $(CFLAGS) -c $< -o $@

obj/read.o: src/core/read.c
	$(CC) $(CFLAGS) -c $< -o $@

# Solução da colisão: Nomeando o objeto como Cadastro_c.o
obj/Cadastro_c.o: src/core/Cadastro.c
	$(CC) $(CFLAGS) -c $< -o $@

# --- Regras de compilação do Assembly ---
obj/Arquivo_asm.o: src/data/Arquivo.asm
	$(AS) $(ASFLAGS) $< -o $@

# Solução da colisão: Nomeando o objeto como Cadastro_asm.o
obj/Cadastro_asm.o: src/data/Cadastro.asm
	$(AS) $(ASFLAGS) $< -o $@

obj/Listar_dados_asm.o: src/data/Listar_dados.asm
	$(AS) $(ASFLAGS) $< -o $@

# ==========================================
# LIMPEZA
# ==========================================
clean:
	rm -f obj/*.o $(TARGET)