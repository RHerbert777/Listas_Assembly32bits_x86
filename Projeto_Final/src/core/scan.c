/* Menu estrutura -------------------------------------------
* [1]: Buscas:
* --[1]: Listar_Livros // que podem ser tomados emprestimos
* --[2]: Listar_Alunos
* ----[?] Digite o numero do aluno para ver emprestimos
* ----[0] Voltar
* --[0]: Voltar
* [2]: Cadastro:
* --[1]: Aluno
* --[2]: Livro
* --[0]: Voltar
* [3]: Emprestimo:
* --[1]: Iniciar_emprestimo
* --[2]: Devolução_de_emprestimo
* --[0]: Voltar
* [4]: Remover:
* --[1]: Aluno
* --[2]: Livro
* --[0]: Voltar
* [0]: Sair
* --[1]: Fechar programa e salvar
* --[2]: Fechar programa e atualizar dia  
*/

#include <stdio.h>

void scan_opcao(int *opcao) {
    printf("\n--- SISTEMA DA BIBLIOTECA ---\n");
    while(1){
        printf("[1]: Buscas\n");
        printf("[2]: Cadastros\n");
        printf("[3]: Emprestimos\n");
        printf("[4]: Remover\n");
        printf("[0]: Sair\n");
        printf("Escolha: ");

        // Apenas UMA leitura, usando o ponteiro direto (sem o &)
        if (scanf("%d", opcao) != 1) {
            while(getchar() != '\n'); // Vassoura para limpar letras!
            printf("[!] Opcao invalida! Digite numeros.\n\n");
            continue;
        }

        // Limite ajustado para refletir o novo menu de 0 a 4
        if (*opcao < 0 || *opcao > 4) {
            printf("[!] Opcao invalida! Tente novamente.\n\n");
            continue;
        }
        
        break;
    }
    // Limpar o terminal após a escolha correta
    printf("\033[H\033[J");
}

void scan_sub_opcao(int opcao, int *sub_opcao) {
    if (opcao == 1) { // BUSCAS
        while(1) {
            printf("\n--- BUSCAS ---\n");
            printf("[1] Listar Livros\n");
            printf("[2] Listar Alunos\n");
            printf("[0] Voltar\n");
            printf("Escolha: ");
            
            if (scanf("%d", sub_opcao) != 1) {
                while(getchar() != '\n');
                printf("[!] Digite numeros.\n");
                continue;
            }

            if (*sub_opcao < 0 || *sub_opcao > 2) {
                printf("[!] Opcao invalida!\n");
                continue;
            }
            break;
        }
        printf("\033[H\033[J");
        
    } else if (opcao == 2) { // CADASTROS
        while(1) {
            printf("\n--- CADASTROS ---\n");
            printf("[1] Aluno\n");
            printf("[2] Livro\n");
            printf("[0] Voltar\n");
            printf("Escolha: ");
            
            if (scanf("%d", sub_opcao) != 1) {
                while(getchar() != '\n');
                printf("[!] Digite numeros.\n");
                continue;
            }

            if (*sub_opcao < 0 || *sub_opcao > 2) {
                printf("[!] Opcao invalida!\n");
                continue;
            }
            break;
        }
        printf("\033[H\033[J");

    } else if(opcao == 3) { // EMPRESTIMOS
        while(1) {
            printf("\n--- EMPRESTIMOS ---\n");
            printf("[1] Iniciar Emprestimo\n");
            printf("[2] Devolucao de Emprestimo\n");
            printf("[0] Voltar\n");
            printf("Escolha: ");
            
            if (scanf("%d", sub_opcao) != 1) {
                while(getchar() != '\n');
                printf("[!] Digite numeros.\n");
                continue;
            }

            if (*sub_opcao < 0 || *sub_opcao > 2) {
                printf("[!] Opcao invalida!\n");
                continue;
            }
            break;
        }
        printf("\033[H\033[J");

    } else if (opcao == 4) { // REMOVER
        while(1) {
            printf("\n--- REMOVER ---\n");
            printf("[1] Aluno\n");
            printf("[2] Livro\n");
            printf("[0] Voltar\n");
            printf("Escolha: ");
            
            if (scanf("%d", sub_opcao) != 1) {
                while(getchar() != '\n');
                printf("[!] Digite numeros.\n");
                continue;
            }

            if (*sub_opcao < 0 || *sub_opcao > 2) {
                printf("[!] Opcao invalida!\n");
                continue;
            }

            // --- CAMADA DE PROTEÇÃO (REMOVER) ---
            if (*sub_opcao == 1 || *sub_opcao == 2) {
                int confirmacao;
                printf("\n[ATENCAO] Voce esta prestes a remover um registro do sistema.\n");
                printf("Voce deseja continuar com a alteracao? [0] Sim ou [1] Nao\n");
                printf("Escolha: ");
                
                // Se digitar letras ou um número fora de 0 e 1, o sistema aborta por segurança
                if (scanf("%d", &confirmacao) != 1 || confirmacao < 0 || confirmacao > 1) {
                    while(getchar() != '\n');
                    printf("[!] Entrada invalida! Operacao cancelada por seguranca.\n");
                    *sub_opcao = 0; // Transforma a escolha em "Voltar"
                } else if (confirmacao == 1) {
                    printf("[i] Operacao cancelada.\n");
                    *sub_opcao = 0; // Transforma a escolha em "Voltar"
                }
            }
            // ------------------------------------

            break;
        }
        printf("\033[H\033[J");
        
    } else if (opcao == 0) { // O NOVO MENU DE SAÍDA
        while(1) {
            printf("\n--- SAIR DO SISTEMA ---\n");
            printf("[1] Fechar programa e salvar\n");
            printf("[2] Fechar programa e atualizar dia\n");
            printf("[0] Voltar\n");
            printf("Escolha: ");
            
            if (scanf("%d", sub_opcao) != 1) {
                while(getchar() != '\n');
                printf("[!] Digite numeros.\n");
                continue;
            }

            if (*sub_opcao < 0 || *sub_opcao > 2) {
                printf("[!] Opcao invalida!\n");
                continue;
            }

            // --- CAMADA DE PROTEÇÃO (SALVAR NO DISCO) ---
            if (*sub_opcao == 1 || *sub_opcao == 2) {
                int confirmacao;
                printf("\n[ATENCAO] Os dados serao sobrescritos e salvos no disco.\n");
                printf("Voce deseja continuar com a alteracao? [0] Sim ou [1] Nao\n");
                printf("Escolha: ");
                
                // Se digitar letras ou um número fora de 0 e 1, o sistema aborta por segurança
                if (scanf("%d", &confirmacao) != 1 || confirmacao < 0 || confirmacao > 1) {
                    while(getchar() != '\n');
                    printf("[!] Entrada invalida! Operacao cancelada por seguranca.\n");
                    *sub_opcao = 0; // Transforma a escolha em "Voltar"
                } else if (confirmacao == 1) {
                    printf("[i] Salvamento cancelado.\n");
                    *sub_opcao = 0; // Transforma a escolha em "Voltar"
                }
            }
            // --------------------------------------------

            break;
        }
        printf("\033[H\033[J");
    }
}