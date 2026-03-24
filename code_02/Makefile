NOME = Code_02

# Regra principal: cria o executável
$(NOME): $(NOME).o
	ld -m elf_i386 $(NOME).o -o $(NOME) -e main

# Regra intermediária: compila o assembly para objeto
$(NOME).o: $(NOME).asm
	nasm -f elf32 -g $(NOME).asm -o $(NOME).o

# Regra de limpeza: apaga os arquivos gerados
clean:
	rm -f *.o $(NOME)