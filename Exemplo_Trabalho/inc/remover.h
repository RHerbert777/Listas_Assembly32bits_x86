#ifndef REMOVER_H
#define REMOVER_H
#include <string.h>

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