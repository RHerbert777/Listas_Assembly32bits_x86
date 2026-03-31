NOME = Meu_Programa

# Regra principal: cria o executável
bin/Programa: obj/$(NOME).o
	gcc -m32 -no-pie obj/$(NOME).o -o bin/Programa

# Regra intermediária: compila o assembly para objeto
obj/$(NOME).o: src/$(NOME).asm
	nasm -f elf32 -g src/$(NOME).asm -o obj/$(NOME).o

# Regra de limpeza: apaga os arquivos gerados
clean:
	rm -f obj/*.o bin/Programa