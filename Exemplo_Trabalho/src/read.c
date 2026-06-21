#include "read.h"

// =======================================================
// MENUS PRINCIPAIS
// =======================================================
void scan_opcao(int *opcao) {
    int c;
    printf("\n========================================\n");
    printf("        SISTEMA DE BIBLIOTECA           \n");
    printf("========================================\n");
    printf("1. Listagem e Consultas\n");
    printf("2. Cadastros\n");
    printf("3. Emprestimos e Devolucoes\n");
    printf("4. Edicao (Update)\n");
    printf("5. Exclusao (Delete)\n");
    printf("0. Sair\n");
    printf("========================================\n");
    printf("Escolha uma opcao: ");
    scanf("%d", opcao);
    while ((c = getchar()) != '\n' && c != EOF);
}

void scan_sub_opcao(int opcao, int *sub_opcao) {
    int c;
    printf("\n=======================================\n");
    if (opcao == 1) {
        printf("1. Listar Todos os Livros\n");
        printf("2. Listar Todos os Alunos\n");
        printf("3. Buscar Aluno Específico (Ver Emprestimos)\n"); 
    } else if (opcao == 2) {
        printf("1. Cadastrar Aluno\n");
        printf("2. Cadastrar Livro\n");
    } else if (opcao == 3) {
        printf("1. Realizar Emprestimo\n");
        printf("2. Realizar Devolucao\n");
    } else if (opcao == 4) { 
        printf("1. Editar Aluno !!\n");
        printf("2. Editar Livro !!\n");
    } else if (opcao == 5) {
        printf("1. Remover Aluno\n");
        printf("2. Remover Livro\n");
    } 
    printf("0. Voltar ao Menu Principal\n");
    printf("----------------------------------------\n");
    printf("Escolha uma sub-opcao: ");
    scanf("%d", sub_opcao);
    while ((c = getchar()) != '\n' && c != EOF);
}

// =======================================================
// FUNÇÕES DE LISTAGEM (READ)
// =======================================================
void menu_listar_alunos() {
    int c;
    int alunos_impressos = 0;

    printf("\n========================================\n");
    printf("     SISTEMA DE ARQUIVOS - ALUNOS       \n");
    printf("========================================\n");

    if (total_alunos == 0) {
        printf("[!] O banco de dados esta vazio.\n");
    } else {
        // Varre do índice 0 até ANTES do limite (borda d'agua)
        for (unsigned int i = 0; i < total_alunos; i++) {
            
            // SÓ IMPRIME SE O ALUNO NÃO FOI DELETADO
            if (banco_aluno[i].ativo == 1) {
                printf("--- Aluno [%d] ---\n", alunos_impressos + 1);
                printf("Matricula: %u\n", banco_aluno[i].matricula);
                printf("Nome:      %s\n", banco_aluno[i].nome);
                printf("Telefone:  %s\n", banco_aluno[i].telefone);
                printf("Pendentes: %u/5 livros alugados\n", banco_aluno[i].qtd_emprestimos);
                printf("\n");
                alunos_impressos++;
            }
        }

        if (alunos_impressos == 0) {
            printf("[!] Nao ha nenhum aluno ativo no sistema no momento.\n");
        }
    }
    
    printf("Pressione [ENTER] para voltar ao menu...");
    while ((c = getchar()) != '\n' && c != EOF); 
}
void menu_listar_livros() {
    int c;
    int livros_impressos = 0;

    printf("\n========================================\n");
    printf("     SISTEMA DE ARQUIVOS - LIVROS       \n");
    printf("========================================\n");

    // Proteção inicial: verifica se o "High-Water Mark" está em 0
    if (total_livros == 0) {
        printf("[!] O banco de dados esta vazio. Nenhum livro cadastrado.\n");
    } else {
        // Varre do índice 0 até ANTES do limite (total_livros)
        for (unsigned int i = 0; i < total_livros; i++) {
            
            // SÓ IMPRIME SE O LIVRO NÃO FOI DELETADO
            if (banco_livro[i].ativo == 1) {
                printf("--- Livro [%d] ---\n", livros_impressos + 1);
                printf("ISBN:       %s\n", banco_livro[i].ISBN);
                printf("Nome:       %s\n", banco_livro[i].nome);
                printf("Autor:      %s\n", banco_livro[i].autor);
                printf("Quantidade: %u disponiveis em estoque\n", banco_livro[i].quantidade);
                printf("\n");
                livros_impressos++;
            }
        }

        // Caso o banco tenha livros registrados, mas todos estejam deletados (ativo == 0)
        if (livros_impressos == 0) {
            printf("[!] Nao ha nenhum livro ativo no catalogo no momento.\n");
        }
    }
    
    printf("Pressione [ENTER] para voltar ao menu...");
    while ((c = getchar()) != '\n' && c != EOF); 
}

// =======================================================
// FUNÇÃO DE BUSCA AVANÇADA DE ALUNO
// =======================================================
/*
void menu_buscar_aluno() {
    int c, escolha;
    Aluno *aluno_encontrado = NULL;

    printf("\n========================================\n");
    printf("            BUSCAR ALUNO                \n");
    printf("========================================\n");
    printf("1. Buscar por Matricula\n");
    printf("2. Buscar por Nome\n");
    printf("Escolha o metodo de busca: ");
    scanf("%d", &escolha);
    while ((c = getchar()) != '\n' && c != EOF); 

    if (escolha == 1) {
        unsigned int mat;
        printf("Digite a matricula: ");
        scanf("%u", &mat);
        while ((c = getchar()) != '\n' && c != EOF); 

        // Usa a velocidade do Assembly!
        aluno_encontrado = buscar_aluno_por_matricula_asm(mat);

    } else if (escolha == 2) {
        char nome_busca[50];
        printf("Digite o nome (ou parte dele): ");
        fgets(nome_busca, 50, stdin);
        
        size_t len = strlen(nome_busca);
        if (len > 0 && nome_busca[len-1] == '\n') nome_busca[len-1] = '\0';

        // Varre usando o C para procurar partes de texto (strstr)
        for (unsigned int i = 0; i < total_alunos; i++) {
            if (banco_aluno[i].ativo == 1) {
                // strstr retorna o ponteiro se encontrar o 'nome_busca' dentro de 'nome'
                if (strstr(banco_aluno[i].nome, nome_busca) != NULL) {
                    aluno_encontrado = &banco_aluno[i];
                    break; // Pega o primeiro que bater e sai do loop
                }
            }
        }
    } else {
        printf("[-] Opcao invalida.\n");
        return;
    }

    // ==========================================
    // EXIBIÇÃO DOS RESULTADOS E EMPRÉSTIMOS
    // ==========================================
    if (aluno_encontrado != NULL && aluno_encontrado->ativo == 1) {
        printf("\n+++ ALUNO LOCALIZADO +++\n");
        printf("Matricula: %u\n", aluno_encontrado->matricula);
        printf("Nome:      %s\n", aluno_encontrado->nome);
        printf("Endereco:  %s\n", aluno_encontrado->endereco);
        printf("Telefone:  %s\n", aluno_encontrado->telefone);
        
        printf("\n--- SITUACAO DA MOCHILA (%u/5) ---\n", aluno_encontrado->qtd_emprestimos);
        
        if (aluno_encontrado->qtd_emprestimos > 0) {
            // Se ele tem livros, vamos vasculhar os 5 ponteiros para mostrar os nomes
            for (int i = 0; i < 5; i++) {
                if (aluno_encontrado->emprestimo_aluno[i] != NULL) {
                    // Navegando pelos ponteiros: Aluno -> Emprestimo -> Livro
                    printf("-> Livro: %s | ISBN: %s | Devolver ate: %s\n", 
                           aluno_encontrado->emprestimo_aluno[i]->livro_alugado->nome,
                           aluno_encontrado->emprestimo_aluno[i]->livro_alugado->ISBN,
                           aluno_encontrado->emprestimo_aluno[i]->data_devolucao);
                }
            }
        } else {
            printf("Nenhum livro pendente no momento.\n");
        }

    } else {
        printf("\n[-] Aluno nao encontrado no sistema ou ja deletado.\n");
    }

    printf("\nPressione [ENTER] para voltar ao menu...");
    while ((c = getchar()) != '\n' && c != EOF); 
}
*/