# ==========================================
# CONFIGURAÇÕES GERAIS
# ==========================================
# Nome do executável final
EXEC = bin/Programa

# Ferramentas e Flags (Forçando a arquitetura de 32 bits)
CC = gcc
CFLAGS = -m32 -no-pie -Wall -g

NASM = nasm
ASMFLAGS = -f elf32 -g

# ==========================================
# LISTA DE PEÇAS (OBJETOS)
# ==========================================
# Toda vez que você criar um arquivo novo na pasta src/, 
# basta adicionar o nome dele com a extensão .o aqui.
OBJS = obj/main.o obj/soma.o 

# ==========================================
# REGRA 1: O LINKER (A Montagem Final)
# ==========================================
# O executável depende de TODOS os objetos listados em OBJS.
$(EXEC): $(OBJS)
	@echo "Montando o executável final..."
	$(CC) $(CFLAGS) $(OBJS) -o $(EXEC)
	@echo "[+] Build concluído com sucesso!"

# ==========================================
# REGRA 2: COMPILADOR C (Tradução)
# ==========================================
# Ensina o Make a transformar QUALQUER .c de src/ em um .o em obj/
obj/%.o: src/%.c
	@echo "Compilando C: $<"
	$(CC) $(CFLAGS) -c $< -o $@

# ==========================================
# REGRA 3: ASSEMBLER (Tradução)
# ==========================================
# Ensina o Make a transformar QUALQUER .asm de src/ em um .o em obj/
obj/%.o: src/%.asm
	@echo "Montando ASM: $<"
	$(NASM) $(ASMFLAGS) $< -o $@

# ==========================================
# REGRA 4: LIMPEZA
# ==========================================
clean:
	@echo "Limpando a casa..."
	rm -f obj/*.o $(EXEC)