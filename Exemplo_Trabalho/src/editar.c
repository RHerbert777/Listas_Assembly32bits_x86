#include "editar.h"

//Pasamos para o asembly o endereço do aluno, e com um o buffer da alteração faz a alteração
//e retorna 
void editar_aluno() {
    int c;
    unsigned int mat;
    printf("\nDigite a matricula do aluno que deseja editar: ");
    scanf("%u", &mat);
    while ((c = getchar()) != '\n' && c != EOF);

    //buscamos aluno
    Aluno* aluno = buscar_aluno_por_matricula_asm(mat);

    if (aluno == NULL || aluno->ativo == 0) {
        printf("\n[-] Aluno nao encontrado ou inativo.\n");
        return;
    }

    int opcao;
    // O laço permite editar vários campos sem precisar digitar a matrícula de novo
    while (1) {
        printf("\n========================================\n");
        printf("          EDITANDO ALUNO: %u            \n", aluno->matricula);
        printf("========================================\n");
        printf("[1]: Nome      (Atual: %s)\n", aluno->nome);
        printf("[2]: Telefone  (Atual: %s)\n", aluno->telefone);
        printf("[3]: Endereco  (Atual: %s)\n", aluno->endereco); // Assumindo que tem esse campo
        printf("[0]: Voltar ao Menu Anterior\n");
        printf("----------------------------------------\n");
        printf("Escolha o campo para editar: ");
        scanf("%d", &opcao);
        while ((c = getchar()) != '\n' && c != EOF);

        if (opcao == 0) break;

        char buffer_nome[50];
        char buffer_telefone[15];
        char buffer_endereco[50]; 
        int status; // Variável para receber o 1 (Sucesso) do Assembly

        switch (opcao) {
            case 1:
                printf("\nNovo Nome: ");
                fgets(buffer_nome, 50, stdin);
                buffer_nome[strcspn(buffer_nome, "\n")] = '\0';
                
                // C delega a cópia de memória para o NASM
                status = atualiza_nome_asm(aluno, buffer_nome);
                
                if (status == 1) {
                    printf("[+] Nome atualizado com sucesso via NASM!\n");
                } else {
                    printf("[-] Falha ao atualizar na memoria.\n");
                }
                break;

            case 2:
                printf("\nNovo Telefone: ");
                fgets(buffer_telefone, 15, stdin);
                buffer_telefone[strcspn(buffer_telefone, "\n")] = '\0';
                
                // NASM assume o controle
                status = atualiza_telefone_asm(aluno, buffer_telefone);
                
                if (status == 1) {
                    printf("[+] Telefone atualizado com sucesso via NASM!\n");
                }
                break;

            case 3:
                printf("\nNovo Endereco: ");
                fgets(buffer_endereco, 50, stdin); // Limitado a 50 bytes com segurança
                buffer_endereco[strcspn(buffer_endereco, "\n")] = '\0';
                
                // NASM assume o controle
                status = atualiza_endereco_asm(aluno, buffer_endereco);
                
                if (status == 1) {
                    printf("[+] Endereco atualizado com sucesso via NASM!\n");
                }
                break;

            default:
                printf("\n[-] Opcao invalida.\n");
        }
    }
}

void editar_livro() {
    char isbn_busca[14];
    printf("\nDigite o ISBN do livro que deseja editar: ");
    fgets(isbn_busca, 14, stdin);
    isbn_busca[strcspn(isbn_busca, "\n")] = '\0';

    Livro* livro = buscar_livro_por_isbn_asm(isbn_busca);

    if (livro == NULL || livro->ativo == 0) {
        printf("\n[-] Livro nao encontrado ou inativo.\n");
        return;
    }

    int opcao;
    int _limpa;
    while (1) {
        printf("\n========================================\n");
        printf("         EDITANDO LIVRO: %s             \n", livro->ISBN);
        printf("========================================\n");
        printf("[1]: Titulo     (Atual: %s)\n", livro->nome);
        printf("[2]: Autor      (Atual: %s)\n", livro->autor);
        printf("[3]: Quantidade (Atual: %u)\n", livro->quantidade);
        printf("[0]: Voltar ao Menu Anterior\n");
        printf("----------------------------------------\n");
        printf("Escolha o campo para editar: ");
        scanf("%d", &opcao);
        while ((_limpa = getchar()) != '\n' && _limpa != EOF);

        if (opcao == 0) break;

        // Buffers temporários para garantir a isolação da memória oficial
        char buffer_titulo[50];
        char buffer_autor[50];
        unsigned int nova_qtd;
        int status;

        switch (opcao) {
            case 1:
                printf("\nNovo Titulo: ");
                fgets(buffer_titulo, 50, stdin);
                buffer_titulo[strcspn(buffer_titulo, "\n")] = '\0';
                
                // Passa o ponteiro do livro e o ponteiro do texto para o NASM
                status = atualiza_titulo_livro_asm(livro, buffer_titulo);
                
                if (status == 1) {
                    printf("[+] Titulo atualizado com sucesso via NASM!\n");
                } else {
                    printf("[-] Erro ao atualizar o titulo.\n");
                }
                break;

            case 2:
                printf("\nNovo Autor: ");
                fgets(buffer_autor, 50, stdin);
                buffer_autor[strcspn(buffer_autor, "\n")] = '\0';
                
                // Passa os ponteiros para o NASM copiar byte a byte
                status = atualiza_autor_livro_asm(livro, buffer_autor);
                
                if (status == 1) {
                    printf("[+] Autor atualizado com sucesso via NASM!\n");
                } else {
                    printf("[-] Erro ao atualizar o autor.\n");
                }
                break;

            case 3:
                printf("\nNova Quantidade em Estoque: ");
                scanf("%u", &nova_qtd);
                while ((_limpa = getchar()) != '\n' && _limpa != EOF);
                
                // Aqui passamos o ponteiro da struct e o VALOR numérico direto
                status = atualiza_quantidade_livro_asm(livro, nova_qtd);
                
                if (status == 1) {
                    printf("[+] Quantidade atualizada com sucesso via NASM!\n");
                } else {
                    printf("[-] Erro ao atualizar a quantidade.\n");
                }
                break;

            default:
                printf("\n[-] Opcao invalida.\n");
        }
    }
}

// =====================================================================
// MENU PRINCIPAL DE EDIÇÃO (Chamado pela main)
// =====================================================================
void menu_editar() {
    int c;
    int escolha;
    
    printf("\n========================================\n");
    printf("             MODULO DE EDICAO           \n");
    printf("========================================\n");
    printf("[1]: Editar dados de um Aluno\n");
    printf("[2]: Editar dados de um Livro\n");
    printf("[0]: Voltar\n");
    printf("Escolha a entidade: ");
    scanf("%d", &escolha);
    
     while ((c = getchar()) != '\n' && c != EOF);

    if (escolha == 1) {
        editar_aluno();
    } else if (escolha == 2) {
        editar_livro();
    } else if (escolha != 0) {
        printf("\n[-] Opcao invalida.\n");
    }

    if (escolha != 0) {
        PAUSAR_E_LIMPAR();
    }
}