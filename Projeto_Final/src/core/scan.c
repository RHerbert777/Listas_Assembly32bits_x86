#include <stdio.h>

void scan_opcao(int *opcao) {
    printf("\n--- SISTEMA DA BIBLIOTECA ---\n");
    while(1){
        printf("[1]: Buscas\n");
        printf("[2]: Cadastros\n");
        printf("[3]: Emprestimos\n");
        printf("[4]: Remover\n");
        printf("[5]: Sair (Salvar)\n");
        printf("[0]: Sair e Avancar Dia\n");
        printf("Escolha: ");

        // Apenas UMA leitura, usando o ponteiro direto (sem o &)
        if (scanf("%d", opcao) != 1) {
            while(getchar() != '\n'); // Vassoura para limpar letras!
            printf("[!] Opcao invalida! Digite numeros.\n\n");
            continue;
        }

        if (*opcao < 0 || *opcao > 5) {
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
            printf("[2] Listar Emprestimos\n");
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
            break;
        }
        printf("\033[H\033[J");
        
    } else {
        *sub_opcao = -1; // Para as opções 0 e 5 do menu principal
        printf("\033[H\033[J");
    }
}