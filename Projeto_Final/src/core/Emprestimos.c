// =======================================================
// emprestimos.c - Lógica de Empréstimos e Devoluções
// =======================================================
#include <stdio.h>
#include "scan.h"

// Importando a memória
extern Aluno banco_alunos[100];
extern Livros banco_livros[100];

void menu_iniciar_emprestimo() {
    unsigned int input_matricula, input_id_livro;
    int input_dias;
    int aluno_idx = -1;
    int livro_idx = -1;

    printf("\n========== INICIAR EMPRESTIMO ==========\n");

    // 1. BUSCA E VALIDAÇÃO DO ALUNO
    printf("Digite a Matricula do Aluno: ");
    scanf("%u", &input_matricula);

    for(int i = 0; i < 100; i++) {
        if(banco_alunos[i].Ativo == 1 && banco_alunos[i].Matricula == input_matricula) {
            aluno_idx = i;
            break;
        }
    }

    if (aluno_idx == -1) {
        printf("\n[-] ERRO: Aluno com matricula %u nao encontrado.\n", input_matricula);
        goto fim;
    }

    if (banco_alunos[aluno_idx].Emprestimos_Ativos >= MAX_EMPRESTIMOS) {
        printf("\n[-] ERRO: O aluno '%s' ja atingiu o limite de %d livros simultaneos.\n", 
               banco_alunos[aluno_idx].Nome, MAX_EMPRESTIMOS);
        goto fim;
    }

    // 2. BUSCA E VALIDAÇÃO DO LIVRO
    printf("Digite o ID do Livro: ");
    scanf("%u", &input_id_livro);

    for(int i = 0; i < 100; i++) {
        if(banco_livros[i].Livro_Status == 1 && banco_livros[i].Id == input_id_livro) {
            livro_idx = i;
            break;
        }
    }

    if (livro_idx == -1) {
        printf("\n[-] ERRO: Livro com ID %04u nao encontrado.\n", input_id_livro);
        goto fim;
    }

    if (banco_livros[livro_idx].Quantidade <= 0) {
        printf("\n[-] ERRO: O livro '%s' esta Esgotado no momento.\n", banco_livros[livro_idx].Titulo);
        goto fim;
    }

    // 3. VALIDAÇÃO DE TEMPO (O Cronômetro Relativo)
    printf("Prazo do emprestimo em dias (Maximo 30): ");
    scanf("%d", &input_dias);

    if (input_dias <= 0 || input_dias > 30) {
        printf("\n[-] ERRO: Prazo invalido. Permitido apenas de 1 a 30 dias.\n");
        goto fim;
    }

    // 4. EFETIVAR A TRANSAÇÃO (Alterar as structs na RAM)
    // Procura o primeiro espaço vazio na mochila (Vetor de 5 posições)
    for(int j = 0; j < MAX_EMPRESTIMOS; j++) {
        if(banco_alunos[aluno_idx].Historico[j].Emprestimo_Status == 0) {
            
            // Grava os dados na mochila do aluno
            banco_alunos[aluno_idx].Historico[j].Id_Livro = input_id_livro;
            banco_alunos[aluno_idx].Historico[j].Tempo_Emprestimo = input_dias;
            banco_alunos[aluno_idx].Historico[j].Emprestimo_Status = 1;
            banco_alunos[aluno_idx].Historico[j].Id_Emprestimo = j + 1; // ID local da mochila
            
            // Atualiza os contadores gerais
            banco_alunos[aluno_idx].Emprestimos_Ativos++;
            banco_livros[livro_idx].Quantidade--;
            
            printf("\n[+] SUCESSO! Emprestimo realizado.\n");
            printf("[i] Aluno: %s\n", banco_alunos[aluno_idx].Nome);
            printf("[i] Livro: %s\n", banco_livros[livro_idx].Titulo);
            printf("[i] O aluno tem %d dias antes da multa.\n", input_dias);
            break;
        }
    }

fim:
    printf("========================================\n");
    printf("\nPressione ENTER para voltar...");
    while(getchar() != '\n');
    getchar();
}