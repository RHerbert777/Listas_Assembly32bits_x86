#include "cadastrar.h"
#include "editar.h"
#include "read.h"
#include "remover.h"
/*******************************************************
 * _  _   ___
 * | || | | _ \    Arquivo: main.c
 * | __ | |   /    Autor: Herbert Renner (RHerbert777)
 * |_||_| |_|_\    Data: 07/07/2026
 *
 * Descrição:   CRUD - Sistema de biblioteca desenvolvido na disciplina de
 * organização de computadores linguagem e montagem 1 que utiliza o asembly NASM
 * de 32bits
 *******************************************************/

Aluno banco_aluno[50];
unsigned int total_alunos = 0;

Livro banco_livro[50];
unsigned int total_livros = 0;

Emprestimo banco_emprestimo[250];
unsigned int total_emprestimos_gerais = 0;

// NÚCLEO DO SISTEMA
int main() {
  int opcao, sub_opcao;

  while (1) {
    scan_opcao(&opcao);

    if (opcao == 0) {
      printf("\nEncerrando o sistema de biblioteca...\n");
      break;  // Sai do while(1) e finaliza o programa
    }
    switch (opcao) {
      case 1:  // Listagem e Consultas
        scan_sub_opcao(opcao, &sub_opcao);
        switch (sub_opcao) {
          case 1:
            menu_listar_livros();
            break;
          case 2:
            menu_listar_alunos();
            break;
          case 3:
            menu_buscar_aluno();
            break;
          case 4:
            menu_buscar_livro();
            break;
          case 0:
            continue;
          default:
            printf("\nOpcao invalida!\n");
        }
        break;

      case 2:  // Cadastros
        scan_sub_opcao(opcao, &sub_opcao);
        switch (sub_opcao) {
          case 1:
            menu_cadastrar_aluno();
            break;
          case 2:
            menu_cadastrar_livro();
            break;
          case 0:
            continue;
          default:
            printf("\nOpcao invalida!\n");
        }
        break;

      case 3:  // Emprestimos e Devolucoes
        scan_sub_opcao(opcao, &sub_opcao);
        switch (sub_opcao) {
          case 1:
            menu_emprestimos();
            break;
          case 2:
            menu_devolucao();
            break;
          case 0:
            continue;
          default:
            printf("\nOpcao invalida!\n");
        }
        break;

      case 4:  // Edicao
        menu_editar();
        break;

      case 5:  // Exclusao
        scan_sub_opcao(opcao, &sub_opcao);
        switch (sub_opcao) {
          case 1:
            menu_remover_aluno();
            break;
          case 2:
            menu_remover_livro();
            break;
          case 0:
            continue;
          default:
            printf("\nOpcao invalida!\n");
        }
        break;

      default:
        printf("\nOpcao invalida! Tente novamente.\n");
        break;
    }
  }

  return 0;
}