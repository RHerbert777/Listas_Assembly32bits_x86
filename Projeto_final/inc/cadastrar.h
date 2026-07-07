#ifndef CADASTRAR_H
#define CADASTRAR_H
#include <stdbool.h>
#include <stdio.h>

#include "struct.h"

#define PAUSAR_E_LIMPAR()                                      \
  do {                                                         \
    int _macro_c;                                              \
    printf("\nPressione [ENTER] para voltar ao menu...");      \
    while ((_macro_c = getchar()) != '\n' && _macro_c != EOF); \
    printf("\033[2J\033[H");                                   \
  } while (0)

extern int cadastrar_aluno_asm(Aluno* temp);
extern int cadastrar_livro_asm(Livro* temp);
extern Aluno* buscar_aluno_por_matricula_asm(unsigned int matricula);
extern Livro* buscar_livro_por_isbn_asm(char* isbn);

void menu_cadastrar_aluno();

void menu_cadastrar_livro();

void menu_emprestimos();

#endif
