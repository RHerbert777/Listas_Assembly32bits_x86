#include "remover.h"
#include <stdio.h>
extern int devolver_livro_asm(unsigned int matricula, char* isbn);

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
        // Se o usuário digitou mais de 13 letras, limpa o resto do buffer
        while ((c = getchar()) != '\n' && c != EOF);
    }

    //chamamos o asm
    int status = devolver_livro_asm(matricula, isbn);

    // retorno
    if (status == 1) {
        printf("[+] Devolucao realizada com sucesso! Estoque devolvido.\n");
    } else {
        printf("[-] Falha: Emprestimo ativo nao encontrado para estes dados.\n");
    }
}
