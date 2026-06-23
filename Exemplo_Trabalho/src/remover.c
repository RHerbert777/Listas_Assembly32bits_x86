#include "remover.h"
#include <stdio.h>
#include "struct.h"

extern Aluno* buscar_aluno_por_matricula_asm(unsigned int matricula);
extern Livro* buscar_livro_por_isbn_asm(char* isbn);
extern int    verifica_pendencia_aluno_asm(Aluno* aluno_alvo);
extern int    verifica_pendencia_livro_asm(Livro* livro_alvo);
extern int    comparar_strings_asm(char* str1, char* str2);
//busacamos o aluno, procuramos o emprestimo especifico dentre os 5 posiveis 
//verificamos se é compativel com o que o usuario digitou
//desativamos o emprestimo e removemos o ponteiro dele em aluno 
void menu_devolucao() {
    unsigned int matricula;
    char isbn[14];
    int c;

    printf("\n========================================\n");
    printf("           DEVOLUCAO DE LIVRO           \n");
    printf("========================================\n");

    printf("Digite a matricula do aluno: ");
    scanf("%u", &matricula);

    while ((c = getchar()) != '\n' && c != EOF);

    printf("Digite o ISBN do livro (13 digitos): ");
    fgets(isbn, 14, stdin); 

    size_t len = strlen(isbn);
    if (len > 0 && isbn[len-1] == '\n') {
        isbn[len-1] = '\0'; // Substitui o Enter pelo terminador nulo da string
    } else {
        while ((c = getchar()) != '\n' && c != EOF);
    }
    
    Aluno* aluno_encontrado = buscar_aluno_por_matricula_asm(matricula);

    if (aluno_encontrado != NULL) {
        int devolvido = 0;
        printf("aluno encontrado");
        //veremos os emprestimos desse aluno
        for (int i = 0; i < 5; i++) {
            
            // Verifica se existe algum
            if (aluno_encontrado->emprestimo_aluno[i] != NULL) {
                
                // Pula para o Livro e verifica se o ISBN bate com o que foi digitado
                //! Modularizar essa parte de verificar o ISBN para o NASM
                if (comparar_strings_asm(aluno_encontrado->emprestimo_aluno[i]->livro_alugado->ISBN, isbn) == 1) {
                    //Devolvemos 1 para o estoque na prateleira
                    aluno_encontrado->emprestimo_aluno[i]->livro_alugado->quantidade++;

                    // desativamos o emprestimo
                    aluno_encontrado->emprestimo_aluno[i]->ativo = 0;

                    // removemos o ponteiro do emprestimo
                    aluno_encontrado->emprestimo_aluno[i] = NULL;
                    
                    // diminuimos o contador de emprestimos ativos
                    if (aluno_encontrado->qtd_emprestimos > 0) {
                        aluno_encontrado->qtd_emprestimos--;
                    }

                    devolvido = 1;
                    printf("[+] Devolucao realizada com sucesso! Vinculo desfeito.\n");
                    break;
                }
            }
        }

        if (devolvido == 0) {
            printf("[-] Falha: O aluno nao possui nenhum emprestimo ativo com este ISBN.\n");
            printf("Pressione [ENTER] para voltar ao menu...");
            while ((c = getchar()) != '\n' && c != EOF); 
        }

    } else {
        printf("[-] Falha: Aluno nao encontrado no sistema.\n");
        printf("Pressione [ENTER] para voltar ao menu...");
        while ((c = getchar()) != '\n' && c != EOF); 
    }
}

//como temos a flag para de ativo, basta dizermos qual aluno gostariamos de remover e colocarmos a flag em 0
// Certifique-se de que a sua função de busca externa está declarada
void menu_remover_livro() {
    char isbn[14];
    int c;

    printf("\n========================================\n");
    printf("           REMOVER LIVRO                \n");
    printf("========================================\n");

    printf("Digite o ISBN do livro a ser removido (13 digitos): ");
    fgets(isbn, 14, stdin); 
    size_t len = strlen(isbn);
    if (len > 0 && isbn[len-1] == '\n') {
        isbn[len-1] = '\0';
    } else {
        while ((c = getchar()) != '\n' && c != EOF);
    }

    //Busca o ponteiro do livro pelo isbn
    Livro* livro_alvo = buscar_livro_por_isbn_asm(isbn);

    // Se a busca falhou ou o livro já estava deletado (ativo == 0)
    if (livro_alvo == NULL || livro_alvo->ativo == 0) {
        printf("[-] Falha: Livro nao encontrado no catalogo.\n");
        
        printf("Pressione [ENTER] para voltar ao menu...");
        while ((c = getchar()) != '\n' && c != EOF);
        
        return;
    }
    
    int tem_pendencia = verifica_pendencia_livro_asm(livro_alvo);

    if (tem_pendencia == 1) {
        printf("[-] OPERACAO BLOQUEADA! Nao e possivel excluir este livro.\n");
        printf("    Existem copias atualmente alugadas. Aguarde a devolucao.\n");
        printf("Pressione [ENTER] para voltar ao menu...");
        while ((c = getchar()) != '\n' && c != EOF); 
    } else {
        // 3. Exclusão Lógica!
        livro_alvo->ativo = 0;
        printf("[+] Sucesso! O livro foi removido do catalogo.\n");
        printf("Pressione [ENTER] para voltar ao menu...");
        while ((c = getchar()) != '\n' && c != EOF); 
    }
}
//Buscamos na variavel aluno quntidade de emprestimos ativos, se 0 podemos desativar o cadastro
//senão a operação é cancelada
void menu_remover_aluno() {
    unsigned int matricula;
    int c;

    printf("\n========================================\n");
    printf("           REMOVER ALUNO                \n");
    printf("========================================\n");

    printf("Digite a matricula do aluno a ser removido: ");
    scanf("%u", &matricula);
    while ((c = getchar()) != '\n' && c != EOF); 

    //buscamos aluno
    Aluno* aluno_alvo = buscar_aluno_por_matricula_asm(matricula);

    // Se a busca falhou ou o aluno já estava deletado logicamente
    if (aluno_alvo == NULL || aluno_alvo->ativo == 0) {
        printf("[-] Falha: Aluno nao encontrado no sistema.\n");
        
        printf("Pressione [ENTER] para voltar ao menu...");
        while ((c = getchar()) != '\n' && c != EOF);        
        
        return;
    }

    int status = verifica_pendencia_aluno_asm(aluno_alvo);

    if (status == 1) {
        printf("[-] OPERACAO BLOQUEADA! Nao e possivel excluir este aluno.\n");
        printf("    O aluno possui %u livro(s) pendente(s) para devolucao.\n", aluno_alvo->qtd_emprestimos);
        printf("Pressione [ENTER] para voltar ao menu...");
        while ((c = getchar()) != '\n' && c != EOF);        
    }else {
        printf("[+] Sucesso! O cadastro do aluno foi removido do sistema.\n");
        printf("Pressione [ENTER] para voltar ao menu...");
        while ((c = getchar()) != '\n' && c != EOF);
    }
}