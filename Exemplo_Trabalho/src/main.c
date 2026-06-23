#include "cadastrar.h"
#include "remover.h"
#include "read.h"
#include "editar.h"

/*
!IDEIAS

!ERROS
!livro
* não deve ser posivel add numeros no nome do autor
* -1 na quantidade gera estouro de memoria, limitar numeros negativos

* Não esta sendo printado os livros alugados na busca por aluno, para garantir não ficar um menu
* gigante vamos limitar a 5 alunos que podem ser impresos e seus livros.

* Padronizar a tela de alunos encontrados

* realocar as funçoes de tolls para cada função asm caracteristica

* segment faul na busca de alunos

*/

//? Outras: colocar printfs para limpar o teminal da sujeira
//? especificação mais detalhada do que pode ser digitado

Aluno banco_aluno[50];
unsigned int total_alunos = 0;

Livro banco_livro[50];
unsigned int total_livros = 0;

Emprestimo banco_emprestimo[250];
unsigned int total_emprestimos_gerais = 0;

// NÚCLEO DO SISTEMA
int main() {   
    int opcao, sub_opcao;

    while(1) {
        scan_opcao(&opcao);
        
        if (opcao == 0) {
            printf("\nEncerrando o sistema de biblioteca...\n");
            break; // Sai do while(1) e finaliza o programa
        }
        //printf("\033[2J\033[1;1H");
        switch (opcao) {
            case 1: // Listagem e Consultas
                scan_sub_opcao(opcao, &sub_opcao);
                switch (sub_opcao) {
                    case 1: menu_listar_livros(); break;
                    case 2: menu_listar_alunos(); break;
                    case 3: menu_buscar_aluno();  break;
                    case 4: menu_buscar_livro();  break;
                    case 0: continue; 
                    default: printf("\nOpcao invalida!\n");
                }
                break;

            case 2: // Cadastros
                scan_sub_opcao(opcao, &sub_opcao);
                switch (sub_opcao) {
                    case 1: menu_cadastrar_aluno(); break;
                    case 2: menu_cadastrar_livro(); break;
                    case 0: continue;
                    default: printf("\nOpcao invalida!\n");
                }
                break;

            case 3:  // Emprestimos e Devolucoes
                scan_sub_opcao(opcao, &sub_opcao);
                switch (sub_opcao) {
                    case 1: menu_emprestimos(); break;
                    case 2: menu_devolucao(); break;
                    case 0: continue;
                    default: printf("\nOpcao invalida!\n");
                }
                break; 

            case 4: // Edicao 
                menu_editar();
                break;

            case 5: // Exclusao 
                scan_sub_opcao(opcao, &sub_opcao);
                switch (sub_opcao) {
                    case 1: menu_remover_aluno(); break;
                    case 2: menu_remover_livro(); break;
                    case 0: continue;
                    default: printf("\nOpcao invalida!\n");
                }
                break;

            default:
                printf("\nOpcao invalida! Tente novamente.\n");
                break;
        }         
    } 
    
    return 0;
}