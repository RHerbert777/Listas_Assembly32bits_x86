// =======================================================
// cadastrar.c - Interface de entrada de dados
// =======================================================
#include <stdio.h>
#include <string.h>
#include "src/core/inc/scan.h"

extern int cadastrar_aluno(Aluno *temp);
extern int cadastrar_livro(Livros *temp);

// Precisamos enxergar o banco para calcular o Auto-Incremento e fazer verificações
extern Aluno banco_alunos[100];
extern Livros banco_livros[100];

void menu_cadastrar_aluno() {
    Aluno temp = {0}; 
    unsigned int input_matricula;
    
    printf("\n========== CADASTRAR NOVO ALUNO ==========\n");
    
    // ---------------------------------------------------
    // LÓGICA DE VERIFICAÇÃO DE DUPLICIDADE (Invisível ao usuário)
    // ---------------------------------------------------
    printf("Digite a Matricula (apenas numeros): ");
    scanf("%u", &input_matricula);

    for(int i = 0; i < 100; i++) {
        // Se encontrar a mesma matrícula já ativa, bloqueia o cadastro
        if(banco_alunos[i].Ativo == 1 && banco_alunos[i].Matricula == input_matricula) {
            printf("\n[-] ERRO: A matricula %u ja esta cadastrada no sistema!\n", input_matricula);
            printf("==========================================\n");
            printf("\nPressione ENTER para voltar...");
            while(getchar() != '\n');
            getchar();
            return; 
        }
    }
    
    temp.Matricula = input_matricula; // Matrícula validada com sucesso
    // ---------------------------------------------------

    printf("Digite o Nome: ");
    while(getchar() != '\n'); 
    scanf("%63[^\n]", temp.Nome); 
    
    temp.Emprestimos_Ativos = 0;
    temp.Ativo = 1;
    
    if (cadastrar_aluno(&temp) == 1) {
        printf("\n[+] Aluno registrado com sucesso!\n");
    } else {
        printf("\n[-] ERRO: O banco de alunos esta cheio (Limite: 100).\n");
    }
    
    printf("==========================================\n");
    printf("\nPressione ENTER para voltar...");
    while(getchar() != '\n');
    getchar(); 
}

void menu_cadastrar_livro() {
    Livros temp = {0};
    char input_titulo[64];
    char input_autor[48];
    int input_quantidade;
    
    printf("\n========== CADASTRAR NOVO LIVRO ==========\n");

    printf("Digite o Titulo: ");
    while(getchar() != '\n');
    scanf("%63[^\n]", input_titulo);
    
    printf("Digite o Autor: ");
    while(getchar() != '\n'); 
    scanf("%47[^\n]", input_autor);

    printf("Digite a quantidade de exemplares adicionada: ");
    scanf("%d", &input_quantidade);

    // ---------------------------------------------------
    // LÓGICA DE ESTOQUE (Invisível ao usuário)
    // ---------------------------------------------------
    for(int i = 0; i < 100; i++) {
        if(banco_livros[i].Livro_Status == 1 && 
           strcmp(banco_livros[i].Titulo, input_titulo) == 0 && 
           strcmp(banco_livros[i].Autor, input_autor) == 0) {
            
            banco_livros[i].Quantidade += input_quantidade; 
            
            printf("\n[+] Livro ja existia no acervo. Estoque atualizado!\n");
            printf("[i] Nova quantidade de '%s': %d exemplares\n", banco_livros[i].Titulo, banco_livros[i].Quantidade);
            printf("==========================================\n");
            printf("\nPressione ENTER para voltar...");
            while(getchar() != '\n');
            getchar();
            return; 
        }
    }
    // ---------------------------------------------------
    
    // ---------------------------------------------------
    // LÓGICA DE AUTO-INCREMENTO INTERNO 
    // ---------------------------------------------------
    unsigned int maior_id = 0;
    for(int i = 0; i < 100; i++) {
        if(banco_livros[i].Livro_Status == 1 && banco_livros[i].Id > maior_id) {
            maior_id = banco_livros[i].Id;
        }
    }
    temp.Id = maior_id + 1; //gera o id
    // ---------------------------------------------------

    strcpy(temp.Titulo, input_titulo);
    strcpy(temp.Autor, input_autor);
    
    temp.Quantidade = input_quantidade;
    temp.Livro_Status = 1;
    
    if (cadastrar_livro(&temp) == 1) {
        printf("\n[+] Livro registrado no acervo com sucesso!\n");
        printf("[i] ID interno gerado pelo sistema: %u\n", temp.Id);
    } else {
        printf("\n[-] ERRO: O acervo de livros esta cheio (Limite: 100).\n");
    }
    
    printf("==========================================\n");
    printf("\nPressione ENTER para voltar...");
    while(getchar() != '\n');
    getchar();
}