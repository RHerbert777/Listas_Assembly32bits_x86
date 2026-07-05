#include "read.h"

void scan_opcao(int *opcao) {
    int c;
    int temp_val; // A variável intermediária de segurança

    // A Eclusa abraça o menu inteiro
    while (1) {
        printf("\n========================================\n");
        printf("        SISTEMA DE BIBLIOTECA           \n");
        printf("========================================\n");
        printf("[1]: Listagem e Consultas\n");
        printf("[2]: Cadastros\n");
        printf("[3]: Emprestimos e Devolucoes\n");
        printf("[4]: Edicao\n");
        printf("[5]: Exclusao\n");
        printf("[0]: Sair\n");
        printf("========================================\n");
        printf("Escolha uma opcao: ");

        // 1. O scanf tenta ler o número e guardar no temp_val
        if (scanf("%d", &temp_val) == 1) {
            
            // Limpa o \n do enter
            while ((c = getchar()) != '\n' && c != EOF); 
            
            // 2. Valida os limites do Menu Principal (0 a 5)
            if (temp_val >= 0 && temp_val <= 5) {
                
                // Sucesso absoluto! Salva no ponteiro e quebra o loop
                *opcao = temp_val; 
                break; 
                
            } else {
                printf("\n[-] Erro: Opcao invalida. Escolha um numero entre 0 e 5.\n");
            }
            
        } else {
            // Se o professor digitar "kkk", o código cai aqui!
            printf("\n[-] Erro: Entrada invalida. Digite apenas numeros.\n");
            
            // Esvazia as letras "kkk" presas no teclado
            while ((c = getchar()) != '\n' && c != EOF); 
        }
    }
    
    // Limpa a tela elegantemente ANTES de chamar o próximo menu
    printf("\033[2J\033[1;1H");
}

void scan_sub_opcao(int opcao, int *sub_opcao) {
    int c;
    int temp_val; // A sua variável temporária de segurança!
    
    // Descobre dinamicamente qual é o maior número válido no menu atual
    int max_op = (opcao == 1) ? 4 : 2; 

    // A Eclusa abraça TUDO, inclusive os prints!
    while (1) {
        printf("\n================================================\n");
        if (opcao == 1) {
            printf("[1]: Listar Todos os Livros\n");
            printf("[2]: Listar Todos os Alunos\n");
            printf("[3]: Buscar Aluno\n");
            printf("[4]: Buscar Livro\n");
        } else if (opcao == 2) {
            printf("[1]: Cadastrar Aluno\n");
            printf("[2]: Cadastrar Livro\n");
        } else if (opcao == 3) {
            printf("[1]: Realizar Emprestimo\n");
            printf("[2]: Realizar Devolucao\n");
        } else if (opcao == 5) {
            printf("[1]: Remover Aluno\n");
            printf("[2]: Remover Livro\n");
        }
        
        printf("[0]: Voltar ao Menu Principal\n");
        printf("------------------------------------------------\n");
        printf("Escolha uma sub-opcao: ");

        // Faz o Scanf direto na temporária
        if (scanf("%d", &temp_val) == 1) {
            
            // Limpa o \n
            while ((c = getchar()) != '\n' && c != EOF); 
            
            // Valida se o número está entre 0 e o limite do menu atual
            if (temp_val >= 0 && temp_val <= max_op) {
                
                // Passou em todos os testes! Salva de forma segura no ponteiro
                *sub_opcao = temp_val; 
                break; // Destranca a eclusa!
                
            } else {
                printf("\n[-] Erro: Opcao invalida. Escolha um numero entre 0 e %d.\n", max_op);
            }
            
        } else {
            printf("\n[-] Erro: Entrada invalida. Digite apenas numeros.\n");
            
            // O usuário digitou letras, limpa o buffer para não dar loop infinito
            while ((c = getchar()) != '\n' && c != EOF); 
        }
    }
}

//lista todos os alunos 
void menu_listar_alunos() {
    int alunos_impressos = 0;

    printf("\n========================================\n");
    printf("           Cadastro - ALUNOS            \n");
    printf("========================================\n");

    if (total_alunos == 0) {
        printf("[!] O banco de dados esta vazio.\n");
    } else {
        //Percore total alunos
        for (unsigned int i = 0; i < total_alunos; i++) {
            
            // Verifica se cadastro ativo
            if (banco_aluno[i].ativo == 1) {
                printf("--- Aluno [%d] ---\n", alunos_impressos + 1);
                printf("Matricula: %u\n", banco_aluno[i].matricula);
                printf("Nome:      %s\n", banco_aluno[i].nome);
                printf("Endereco:  %s\n", banco_aluno[i].endereco);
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
    
PAUSAR_E_LIMPAR();
}
void menu_listar_livros() {
    int livros_impressos = 0;

    printf("\n========================================\n");
    printf("           Cadastro - LIVROS            \n");
    printf("========================================\n");

    if (total_livros == 0) {
        printf("[!] O banco de dados esta vazio. Nenhum livro cadastrado.\n");
    } else {
        for (unsigned int i = 0; i < total_livros; i++) {
            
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

        if (livros_impressos == 0) {
            printf("[!] Nao ha nenhum livro ativo no catalogo no momento.\n");
        }
    }
    
PAUSAR_E_LIMPAR();
}

//Busco por matricula, chamamos a externa do NASM recebemos o ponteiro e printamos
//Busca por nome usamos uma união entre C e NASM 
void menu_buscar_aluno() {
    int escolha;
    Aluno* resultados[50]; //vetor dos ponteiros
    int qtd_encontrados = 0;

    printf("\n========================================\n");
    printf("            BUSCAR - ALUNO              \n");
    printf("========================================\n");
    printf("[1]: Buscar por Matricula\n");
    printf("[2]: Buscar por Nome\n");
    printf("Escolha o metodo de busca: ");
    scanf("%d", &escolha);
    
    // Limpeza rápida do buffer
    int _limpa; while ((_limpa = getchar()) != '\n' && _limpa != EOF); 
    
    //Busca matricula
    if (escolha == 1) {
        unsigned int mat;
        printf("Digite a matricula: ");
        scanf("%u", &mat);
        while ((_limpa = getchar()) != '\n' && _limpa != EOF); 

        Aluno* aluno_encontrado = buscar_aluno_por_matricula_asm(mat);

        if (aluno_encontrado != NULL && aluno_encontrado->ativo == 1) {
            resultados[0] = aluno_encontrado; // Guarda na posição 0
            qtd_encontrados = 1;              // Achamos 1
        }

    } else if (escolha == 2) {
        char nome_busca[50];
        printf("Digite a letra ou nome do aluno: ");
        fgets(nome_busca, 50, stdin);
        
        size_t len = strlen(nome_busca);
        if (len > 0 && nome_busca[len-1] == '\n') nome_busca[len-1] = '\0';

        qtd_encontrados = buscar_alunos_por_nome(nome_busca, resultados);

    } else {
        printf("\n[-] Opcao invalida.\n");
        PAUSAR_E_LIMPAR();
        return;
    }

    //impresão
    if (qtd_encontrados == 0) {
        printf("\n[-] Nenhum aluno encontrado no sistema.\n");
    } else {
        printf("\n+++ %d ALUNO(S) LOCALIZADO(S) +++\n", qtd_encontrados);
        
        //imprime a lista 
        //Limitado a 5 alunos por conta da quantidade de livros
        for (int i = 0; i < qtd_encontrados && i < 5; i++) {
            printf("----------------------------------\n");
            printf("Matricula: %u\n", resultados[i]->matricula);
            printf("Nome:      %s\n", resultados[i]->nome);
            printf("Telefone:  %s\n", resultados[i]->telefone);
            printf("Limite:    %u/5 livros alugados\n", resultados[i]->qtd_emprestimos);

            if (resultados[i]->qtd_emprestimos > 0) {
                printf("Livros pendentes:\n");
                for (unsigned int j = 0; j < resultados[i]->qtd_emprestimos && j < 5; j++) {
                    // O NASM faz todo o trabalho sujo de pular os ponteiros
                    Livro* livro_pendente = obter_livro_emprestado_asm(resultados[i], j);

                    Emprestimo* dados_emprestimo = resultados[i]->emprestimo_aluno[j];

                    // Se o NASM não retornou NULL, o livro existe
                    if (livro_pendente != NULL) {
                        printf("     > Titulo: %s\n", livro_pendente->nome);
                        printf("       Autor:  %s\n", livro_pendente->autor);
                        printf("       ISBN:   %s\n", livro_pendente->ISBN);
                        printf("       Emprestado: %s\n", dados_emprestimo->data_emprestimo);
                        printf("       Devolucao:  %s\n", dados_emprestimo->data_devolucao);
                        printf("     ....................................\n");                        
                    }
                }
            }
        }
    }

    PAUSAR_E_LIMPAR();
}

// Retorna a quantidade de alunos encontrados
// e preenche o vetor 'resultados' com os ponteiros da memória.
// Utilizamos a logica de percoremos com um for e mandamos para o NASM duas strings que serão
// comparadas e retornara se iguais 
int buscar_alunos_por_nome(char* nome_busca, Aluno* resultados[]) {
    int qtd_encontrados = 0;

    for (unsigned int i = 0; i < total_alunos; i++) {
        if (banco_aluno[i].ativo == 1) {
            
            // O Assembly analisa as strings
            int encontrado = verificar_prefixo_asm(banco_aluno[i].nome, nome_busca);
            
            if (encontrado == 1) {
                if (encontrado == 1 && qtd_encontrados < 50) { // guarda limite
                    resultados[qtd_encontrados] = &banco_aluno[i];
                    qtd_encontrados++;
                }
            }
        }
    }
    
    return qtd_encontrados;
}

//comparamos e armazenamos o vetor de resultaodos compativeis
int buscar_livros_por_nome(char* nome_busca, Livro* resultados[]) {
    int qtd_encontrados = 0;

    for (unsigned int i = 0; i < total_livros; i++) {
        if (banco_livro[i].ativo == 1) {
            
            int encontrado = verificar_prefixo_asm(banco_livro[i].nome, nome_busca);
            
            if (encontrado == 1) {
                resultados[qtd_encontrados] = &banco_livro[i];
                qtd_encontrados++;
            }
        }
    }
    
    return qtd_encontrados;
}

void menu_buscar_livro() {
    int c;
    int escolha;
    
    Livro* resultados[50]; 
    int qtd_encontrados = 0;

    printf("\n========================================\n");
    printf("            BUSCAR LIVRO                \n");
    printf("========================================\n");
    printf("[1]. Buscar por ISBN \n");
    printf("[2]. Buscar por Titulo \n");
    printf("Escolha o metodo de busca: ");
    scanf("%d", &escolha);
    
    while ((c = getchar()) != '\n' && c != EOF);

    if (escolha == 1) {
        char isbn_busca[14];
        printf("Digite o ISBN (13 digitos): ");
        fgets(isbn_busca, 14, stdin);
        
        isbn_busca[strcspn(isbn_busca, "\n")] = '\0';

        Livro* livro_encontrado = buscar_livro_por_isbn_asm(isbn_busca);

        if (livro_encontrado != NULL && livro_encontrado->ativo == 1) {
            resultados[0] = livro_encontrado; // Guarda na posição 0
            qtd_encontrados = 1;              // Confirma que achou 1
        }

    } else if (escolha == 2) {
        char titulo_busca[50];
        printf("Digite a letra ou titulo do livro: ");
        fgets(titulo_busca, 50, stdin);
        
        titulo_busca[strcspn(titulo_busca, "\n")] = '\0';

        // A função já preenche o vetor e nos devolve a quantidade
        qtd_encontrados = buscar_livros_por_nome(titulo_busca, resultados);

    } else {
        printf("\n[-] Opcao invalida.\n");
        PAUSAR_E_LIMPAR();
        return;
    }
    //impresão
    if (qtd_encontrados == 0) {
        printf("\n[-] Nenhum livro correspondente encontrado no sistema.\n");
    } else {
        printf("\n+++ %d LIVRO(S) LOCALIZADO(S) +++\n", qtd_encontrados);
        
        for (int i = 0; i < qtd_encontrados; i++) {
            printf("----------------------------------\n");
            printf("ISBN:       %s\n", resultados[i]->ISBN);
            printf("Titulo:     %s\n", resultados[i]->nome);
            printf("Autor:      %s\n", resultados[i]->autor);
            printf("Quantidade: %u disponiveis em estoque\n", resultados[i]->quantidade);
        }
    }

    PAUSAR_E_LIMPAR(); 
}
