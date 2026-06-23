#ifndef READ_H
#define READ_H
#include <stdio.h>
#include <stdio.h>
#include <string.h>
#include "struct.h"

#define PAUSAR_E_LIMPAR() do { \
    int _macro_c; \
    printf("\nPressione [ENTER] para voltar ao menu..."); \
    while ((_macro_c = getchar()) != '\n' && _macro_c != EOF); \
    printf("\033[2J\033[H"); \
} while(0)

void scan_opcao(int *opcao);

void scan_sub_opcao(int opcao, int *sub_opcao);

void menu_listar_alunos();

void menu_listar_livros();

int buscar_alunos_por_nome(char* nome_busca, Aluno* resultados[]);

void menu_buscar_aluno();

void menu_buscar_livro();

#endif
