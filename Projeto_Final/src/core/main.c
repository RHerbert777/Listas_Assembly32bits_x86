#include <stdio.h>
#include "scan.h"
#include "read.h"
#include "Cadastro.h"
#include <stdbool.h>

//*Salvar e subscrever
extern void salvar_dados_asm();
extern void carregar_dados_asm();
extern Aluno banco_alunos[100];
extern Livros banco_livros[100];

// Declarando as funções de listagem em C que criamos no listas.c
extern void listar_livros_c();
extern void listar_alunos_a();

extern void atualizar_dia_asm();

int main() {
    int opcao, sub_opcao;
    
    // Traz o banco de dados do disco para a RAM antes de tudo
    carregar_dados_asm(); 
    
    while(1) {
        
        scan_opcao(&opcao); // Essa função segura o usuário até ele digitar 0 a 4
        
        switch (opcao) {
            // ==========================================
            case 1: // TELA DE BUSCAS
            // ==========================================
                scan_sub_opcao(opcao, &sub_opcao);
                
                switch (sub_opcao) {
                    case 1:
                        //! listar_livros_c();
                        break;
                    case 2:
                        //! listar_alunos_a();
                        break;
                    case 0:
                        continue; // MÁGICA! Ignora o resto e volta pro topo do while(1)
                }
                break; // OBRIGATÓRIO: Impede que o case 1 invada o case 2!

            // ==========================================
            case 2: // TELA DE CADASTROS
            // ==========================================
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
                break; // OBRIGATÓRIO: Impede que o case 2 invada o case 3!

            // ==========================================
            case 3: // TELA DE EMPRÉSTIMOS
            // ==========================================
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

            // ==========================================
            case 4: // TELA DE REMOVER
            // ==========================================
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

            // ==========================================
            case 0: // TELA DE SAIR DO SISTEMA / AVANÇAR DIA
            // ==========================================
                scan_sub_opcao(opcao, &sub_opcao);
                
                switch (sub_opcao) {
                    case 1: // Fechar programa e salvar
                        //! salvar_dados_asm();
                        printf("Saindo... Dados salvos.\n");
                        return 0; // O 'return' mata a main inteira
                        
                    case 2: // Fechar programa e atualizar dia
                        //! atualizar_dia_asm();
                        //! salvar_dados_asm(); // Lembra de salvar depois de avançar!
                        printf("Dia avancado... Multas atualizadas. Saindo do sistema.\n");
                        return 0; 
                        
                    case 0: // Voltar ao menu principal
                        continue; 
                }
                break;

            default:
                printf("Opcao invalida! Tente novamente.\n");
                break;
        } 
        // Fim do switch(opcao)
        
    } 
    // Fim do while(1)

    return 0;
}