#ifndef READ_H
#define READ_H
#include <stdio.h>
#include <stdio.h>
#include <string.h>
#include "struct.h"

void scan_opcao(int *opcao);

void scan_sub_opcao(int opcao, int *sub_opcao);

void menu_listar_alunos();

void menu_listar_livros();

#endif
