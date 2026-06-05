/*     Menu estrutura -------------------------------------------
*    [1]: Buscas:
*    --[1]: Listar_Livros // que podem ser tomados emprestimos
*    --[2]: Listar_Emprestimos
*    --[0]: Voltar
*    [2]: Cadastro:
*    --[1]: Aluno
*    --[2]: Livro
*    --[0]: Voltar
*    [3]: Emprestimo:
*    --[1]: Iniciar_emprestimo
*    --[2]: Devolução_de_emprestimo
*    --[0]: Voltar
*    [4]: Remover:
*    --[1]: Aluno
*    --[2]: Livro
*    --[0]: Voltar
*    [5]: Sair
*    [0]: Finalizar_Dia  
*/

#include <stdio.h>
#include <scan.h>

//!finalizar as estucts e levalas ao arquivo.h 
typedef struct {
    int id;
    char nome[64];
    char matricula[6];
    char pad[2];
    int emprestimos;  
    int ativo;
} Aluno;
//! Ajustar as chamadas internas
extern void aluno_cadastrar_asm(Aluno *a);
extern void carregar_dados_asm();
extern void salvar_dados_asm();
extern void atualizar_dia_asm();

int main() {
    int opcao, sub_opcao;
    
    // Traz o banco de dados do disco para a RAM antes de tudo
    //! carregar_dados_asm(); 
    
    while(1) {
        
        scan_opcao(&opcao); // Essa função segura o usuário até ele digitar 0 a 5
        
        switch (opcao) {
            // ==========================================
            case 1: // TELA DE BUSCAS
            // ==========================================
                scan_sub_opcao(opcao, &sub_opcao);
                
                switch (sub_opcao) {
                    case 1:
                        //! listar_livros_asm();
                        break;
                    case 2:
                        //! listar_emprestimos_asm();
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
            case 5: // SAIR DO SISTEMA
            // ==========================================
                //! salvar_dados_asm();
                printf("Saindo... Dados salvos.\n");
                return 0; // O 'return' mata a main inteira

            // ==========================================
            case 0: // AVANÇAR DIA
            // ==========================================
                //! atualizar_dia_asm();
                //! salvar_dados_asm(); // Lembra de salvar depois de avançar!
                printf("Dia avancado... Multas atualizadas.\n");
                // Um 'continue' aqui faz o menu principal reaparecer após atualizar o dia
                continue; 

            default:
                printf("Opcao invalida! Tente novamente.\n");
                break;
        } 
        // Fim do switch(opcao)
        
    } 
    // Fim do while(1)

    return 0;
}