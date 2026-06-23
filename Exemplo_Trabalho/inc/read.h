#ifndef READ_H
#define READ_H
#include <stdio.h>
#include <stdio.h>
#include <string.h>
#include "struct.h"

extern int verificar_prefixo_asm(char* texto_banco, char* texto_busca);
extern Aluno* buscar_aluno_por_matricula_asm(unsigned int matricula);
extern Livro* obter_livro_emprestado_asm(Aluno* aluno, int indice);
extern int    comparar_strings_asm(char* str1, char* str2);
extern Livro* buscar_livro_por_isbn_asm(char* isbn);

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
