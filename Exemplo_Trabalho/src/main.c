#include "cadastrar.h"
/*
!IDEIAS
* Um menu semelhante a BBB utilizando chamada de sistema com uma seta <-- 



!ERROS de execução alunos
? Resolver primeiro os problemas dos alunos
? matricula filtra perfeitamente
? Telefone perfeito Filtrando letras e quantidade
? Verificação de telefone não permite digitar letras
? a verificação por matricula funciona não permite duas matriculas identicas
? a verificação do nome funciona, não permite nada alem de letras

!livro
? A identificação do ISBN funciona
? ISBN segment fault ao colocar letras, mais que 13 ou menos que 13 digitos
? O livro é encontrado e atualiza quantidade

* O C não esta tratando coretamente os 3 retornos
* não deve ser posivel add numeros no nome do autor
* -1 na quantidade gera estouro de memoria, limitar numeros negativos


!empretimo
? a busca pela matricula funciona
* Não se consegue localizar o livro
*/

//? Outras: colocar printfs para limpar o teminal da sujeira

extern void menu_cadastrar_aluno();
extern void menu_cadastrar_livro();
extern void menu_emprestimos();

Aluno banco_aluno[50];
unsigned int total_alunos = 0;

Livro banco_livro[50];
unsigned int total_livros = 0;

Emprestimo banco_emprestimo[250];
unsigned int total_emprestimos_gerais = 0;
//proximos
void menu_listar_alunos() {
    int c;

    // Proteção: Se o banco estiver vazio, nem tenta imprimir
    if (total_alunos == 0) {
        printf("\n[!] Nenhum aluno cadastrado no banco de dados ainda.\n");
        return;
    }

    printf("\n========================================\n");
    printf("     SISTEMA DE ARQUIVOS - ALUNOS       \n");
    printf("========================================\n");

    // Varre a memória do índice 0 até o último cadastrado
    for (unsigned int i = 0; i <= total_alunos; i++) {
        printf("--- Aluno [%d] ---\n", i + 1);
        printf("Matricula: %u\n", banco_aluno[i].matricula);
        printf("Nome:      %s\n", banco_aluno[i].nome);
        printf("Endereco:  %s\n", banco_aluno[i].endereco);
        printf("Telefone:  %s\n", banco_aluno[i].telefone);
        printf("Limite:    %u/5 livros alugados\n", banco_aluno[i].qtd_emprestimos);
        printf("\n");
    }
    
    printf("Pressione [ENTER] para voltar ao menu...");
    while ((c = getchar()) != '\n' && c != EOF); 
}

void menu_listar_livros() {
    int c;

    if (total_livros == 0) {
        printf("\n[!] Nenhum livro cadastrado no banco de dados ainda.\n");
        return;
    }

    printf("\n========================================\n");
    printf("     SISTEMA DE ARQUIVOS - LIVROS       \n");
    printf("========================================\n");

    for (unsigned int i = 0; i < total_livros; i++) {
        printf("--- Livro [%d] ---\n", i + 1);
        printf("ISBN:       %s\n", banco_livro[i].ISBN);
        printf("Titulo:     %s\n", banco_livro[i].nome);
        printf("Autor:      %s\n", banco_livro[i].autor);
        printf("Quantidade: %u em estoque\n", banco_livro[i].quantidade);
        printf("\n");
    }

    printf("Pressione [ENTER] para voltar ao menu...");
    while ((c = getchar()) != '\n' && c != EOF); 
}


void menu_remover_aluno() { printf("\n[>>] Modulo de Exclusao de Aluno em construcao...\n"); }
void menu_remover_livro() { printf("\n[>>] Modulo de Exclusao de Livro em construcao...\n"); }

void scan_opcao(int *opcao) {
    int c;
    printf("\n========================================\n");
    printf("        SISTEMA DE BIBLIOTECA           \n");
    printf("========================================\n");
    printf("1. Listagem\n");
    printf("2. Cadastros\n");
    printf("3. Emprestimos e Devolucoes\n");
    printf("4. Exclusao\n");
    printf("0. Sair\n");
    printf("========================================\n");
    printf("Escolha uma opcao: ");
    scanf("%d", opcao);
    while ((c = getchar()) != '\n' && c != EOF); // Limpa o buffer
}

void scan_sub_opcao(int opcao, int *sub_opcao) {
    int c;
    printf("\n=======================================\n");
    if (opcao == 1) {
        printf("1. Listar Livros\n");
        printf("2. Listar Alunos\n");
    } else if (opcao == 2) {
        printf("1. Cadastrar Aluno\n");
        printf("2. Cadastrar Livro\n");
    } else if (opcao == 3) {
        printf("1. Realizar Emprestimo\n");
        printf("2. Realizar Devolucao\n");
    } else if (opcao == 4) {
        printf("1. Remover Aluno\n");
        printf("2. Remover Livro\n");
    }
    printf("0. Voltar ao Menu Principal\n");
    printf("----------------------------------------\n");
    printf("Escolha uma sub-opcao: ");
    scanf("%d", sub_opcao);
    while ((c = getchar()) != '\n' && c != EOF);
}

// =========================================================
// NÚCLEO DO SISTEMA
// =========================================================
int main() {
    int opcao, sub_opcao;

    while(1) {
        scan_opcao(&opcao);
        
        if (opcao == 0) {
            printf("Encerrando o sistema...\n");
            break; // Sai do while(1) e finaliza o programa
        }

        switch (opcao) {
            case 1:
                scan_sub_opcao(opcao, &sub_opcao);
                switch (sub_opcao) {
                    case 1: menu_listar_livros(); break;
                    case 2: menu_listar_alunos(); break;
                    case 0: continue; 
                    default: printf("Opcao invalida!\n");
                }
                break;

            case 2:
                scan_sub_opcao(opcao, &sub_opcao);
                switch (sub_opcao) {
                    case 1: menu_cadastrar_aluno(); break;
                    case 2: menu_cadastrar_livro(); break;
                    case 0: continue;
                    default: printf("Opcao invalida!\n");
                }
                break;

            case 3: 
                scan_sub_opcao(opcao, &sub_opcao);
                switch (sub_opcao) {
                    case 1: menu_emprestimos(); break;
                    case 2: menu_devolucao(); break;
                    case 0: continue;
                    default: printf("Opcao invalida!\n");
                }
                break; 

            case 4:
                scan_sub_opcao(opcao, &sub_opcao);
                switch (sub_opcao) {
                    case 1: menu_remover_aluno(); break;
                    case 2: menu_remover_livro(); break;
                    case 0: continue;
                    default: printf("Opcao invalida!\n");
                }
                break;

            default:
                printf("\nOpcao invalida! Tente novamente.\n");
                break;
        }         
    } 
    return 0;
}