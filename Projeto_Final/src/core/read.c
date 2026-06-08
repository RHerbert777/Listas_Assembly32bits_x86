/*
Listar emprestimos apartir de aluno, 
 Aluno: ... Matricula: ... Livros emprestados: ... Multa acumulada: ...
    [1] livro 1 - Tempo restante: ... Multa acumulada: ...
    [2] livro 2 - Tempo restante: ... Multa acumulada: ...
    etc...

Listar livros por ordem alfabetica,
    [1] livro 1 - Autor: ... - Quantidade disponível: ... - Disponível para empréstimo: Sim/Não
    [2] livro 2 - Autor: ... - Quantidade disponível: ... - Disponível para empréstimo: Sim/Não
    etc...

    Listar alunos ordem alfabetica.
*/
//* a ideia vai ser uma lista de alunos e uma lista de livros, a lista de emprestimos vai ser embutida na lista de alunos
//* digitaremos por exemplo 3 que representa o aluno joão isso listará todos os emprestimos do aluno joão multa etc.

#include <stdio.h>
#include "scan.h" // Onde estão suas structs

// Importando a memória bruta que mora lá no arquivo .bss do Assembly!
extern Aluno banco_alunos[100];
extern Livros banco_livros[100];

// =======================================================
// LISTAR ALUNOS Ativos
// =======================================================
void listar_alunos_a() {
    printf("\n========== LISTA DE ALUNOS ATIVOS ==========\n");
    int contador = 0;

    // Varre as 100 gavetas da memória
    for (int i = 0; i < 100; i++) {
        // Só imprime se o byte de status (ativo) for verdadeiro
        if (banco_alunos[i].Ativo == 1) {
            printf("Matricula: %06d | Nome: %s\n", 
                   banco_alunos[i].Matricula, 
                   banco_alunos[i].Nome);
            contador++;
        }
    }

    if (contador == 0) {
        printf("Nenhum aluno cadastrado no sistema.\n");
    }
    printf("============================================\n");
    
    printf("\nPressione ENTER para voltar...");
    while(getchar() != '\n'); // Pausa a tela
}

//lista alunos inativos
void lista_alunos_i(){
    printf("\n========== LISTA DE ALUNOS INATIVOS ==========\n");
    int contador = 0;

    // Varre as 100 gavetas da memória
    for (int i = 0; i < 100; i++) {
        // Só imprime se o byte de status (ativo) for falso E a gaveta não estiver vazia
        if (banco_alunos[i].Ativo != 1 && banco_alunos[i].Matricula != 0) {
            printf("Matricula: %06d | Nome: %s\n", 
                   banco_alunos[i].Matricula, 
                   banco_alunos[i].Nome);
            contador++;
        }
    }

    if (contador == 0) {
        printf("Nenhum aluno cadastrado no sistema.\n");
    }
    printf("============================================\n");
    
    printf("\nPressione ENTER para voltar...");
    while(getchar() != '\n'); // Pausa a tela
}

// =======================================================
// LISTAR LIVROS ATIVOS
// =======================================================
void listar_livros_c() {
    printf("\n========== ACERVO DE LIVROS ==========\n");
    int contador = 0;

    for (int i = 0; i < 100; i++) {
        // Só imprime se o livro realmente existir no sistema
        if (banco_livros[i].Livro_Status == 1) {
            
            // Operador ternário para escrever a disponibilidade de forma amigável
            // CORREÇÃO: Agora verifica matematicamente o estoque em vez da variável deletada
            char* status_txt = (banco_livros[i].Quantidade > 0) ? "Disponivel" : "Esgotado";

            // CORREÇÃO: Printf atualizado para exibir o Autor e a Quantidade em estoque
            printf("ID: %04d | Qtd: %02d | Status: %-10s | Autor: %-15s | Titulo: %s\n", 
                   banco_livros[i].Id, 
                   banco_livros[i].Quantidade,
                   status_txt, 
                   banco_livros[i].Autor,
                   banco_livros[i].Titulo);
            contador++;
        }
    }

    if (contador == 0) {
        printf("Nenhum livro cadastrado no sistema.\n");
    }
    printf("======================================\n");
    
    printf("\nPressione ENTER para voltar...");
    while(getchar() != '\n');
}