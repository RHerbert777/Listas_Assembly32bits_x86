#ifndef EDITAR_H
#define EDITAR_H
#include "struct.h"
#include <stdio.h>
#include <string.h>

extern Aluno* buscar_aluno_por_matricula_asm(unsigned int matricula);
extern Livro* buscar_livro_por_isbn_asm(char* isbn);
extern int    comparar_strings_asm(char* str1, char* str2);

extern int atualiza_nome_asm(Aluno* aluno, char* novo_nome);
extern int atualiza_telefone_asm(Aluno* aluno, char* novo_telefone);
extern int atualiza_endereco_asm(Aluno* aluno, char* novo_endereco);

extern int atualiza_titulo_livro_asm(Livro* livro, char* novo_titulo);
extern int atualiza_autor_livro_asm(Livro* livro, char* novo_autor);
extern int atualiza_quantidade_livro_asm(Livro* livro, unsigned int nova_qtd);

#define PAUSAR_E_LIMPAR() do { \
    int _macro_c; \
    printf("\nPressione [ENTER] para voltar ao menu..."); \
    while ((_macro_c = getchar()) != '\n' && _macro_c != EOF); \
    printf("\033[2J\033[H"); \
} while(0)

void editar_aluno();
void editar_livro();
void menu_editar();

#endif