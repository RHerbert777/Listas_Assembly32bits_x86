#ifndef REMOVER_H
#define REMOVER_H
#include <string.h>
#include <stdio.h>
#include "struct.h"

extern Aluno* buscar_aluno_por_matricula_asm(unsigned int matricula);
extern Livro* buscar_livro_por_isbn_asm(char* isbn);
extern int    verifica_pendencia_aluno_asm(Aluno* aluno_alvo);
extern int    verifica_pendencia_livro_asm(Livro* livro_alvo);
extern int    comparar_strings_asm(char* str1, char* str2);

#define PAUSAR_E_LIMPAR() do { \
    int _macro_c; \
    printf("\nPressione [ENTER] para voltar ao menu..."); \
    while ((_macro_c = getchar()) != '\n' && _macro_c != EOF); \
    printf("\033[2J\033[H"); \
} while(0)

void menu_devolucao();

void menu_remover_livro();

void menu_remover_aluno();

#endif