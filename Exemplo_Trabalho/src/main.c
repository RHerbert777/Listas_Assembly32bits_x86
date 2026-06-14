//!vamos implementar a ideia de dia devolução e multa
#include "cadastrar.h"

int main() {
    int opcao, sub_opcao;

    while(1) {
        
        scan_opcao(&opcao);
        
        switch (opcao) {
            case 1:
                scan_sub_opcao(opcao, &sub_opcao);
                
                switch (sub_opcao) {
                    case 1:
                        //! listar_livros_c();
                        break;
                    case 2:
                        //! listar_alunos_a();
                        break;
                    case 0: continue; // Ignora o resto e volta pro topo do while(1)
                }
                break;

            case 2:
                scan_sub_opcao(opcao, &sub_opcao);
                
                switch (sub_opcao) {
                    case 1:
                        //! aluno_cadastrar_asm();
                        break;
                    case 2:
                        //! cadastrar_livro_asm();
                        break;
                    case 0:
                        continue;
                }
                break;

            case 3: 
                scan_sub_opcao(opcao, &sub_opcao);
                
                switch (sub_opcao) {
                    case 1:
                        //! iniciar_emprestimo_asm();
                        break;
                    case 2:
                        //! devolucao_emprestimo_asm();
                        break;
                    case 0:
                        continue;
                }
                break; 

            case 4:
                scan_sub_opcao(opcao, &sub_opcao);
                
                switch (sub_opcao) {
                    case 1:
                        //! remover_aluno_asm();
                        break;
                    case 2:
                        //! remover_livro_asm();
                        break;
                    case 0:
                        continue;
                }
                break;

           
            case 0:/* sair */break;

            default:
                printf("Opcao invalida! Tente novamente.\n");
                break;
        }         
    } 
    return 0;
}




/*

int main() {
    int opcao;

    do {
        printf("\n===== MATEMATICA - MENU =====\n");
        printf("[1]. Cadastrar aluno\n"); //*Cadastro
        printf("[2]. Cadastrar livro\n");
        printf("[3]. Cadastrar emprestimo\n");

        printf("[2]. Listar alunos\n"); //*listagem
        
        printf("[4]. Remover aluno\n");
        printf("[4]. Remover livro\n");
        printf("[4]. Devolver livro\n");

        printf("[0]. Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: cadastrar(); break;
            case 2: printf("\n[Em breve]\n"); break;
            case 3: printf("\n[Em breve]\n"); break;
            case 4: printf("\n[Em breve]\n"); break;
            case 0: printf("Saindo...\n"); break;
            default: printf("Opcao invalida!\n");
        }

    } while (opcao != 0);

    return 0;
}*/