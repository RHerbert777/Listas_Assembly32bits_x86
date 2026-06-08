#ifndef SCAN_H
#define SCAN_H
#include <stdbool.h>

// Limite maximo de emprestimos que um aluno pode ter simultaneamente
#define MAX_EMPRESTIMOS 5

// =======================================================
// 1. STRUCT INTERNA (16 bytes)
// =======================================================
typedef struct {
    unsigned int Id_Emprestimo;   // 4 bytes
    unsigned int Id_Livro;        // 4 bytes
    int Tempo_Emprestimo;         // 4 bytes (Dias / Multa)
    bool Emprestimo_Status;       // 1 byte
    char Pad[3];                  // 3 bytes -> Total: 16 bytes exatos
} Emprestimo;

// =======================================================
// 2. STRUCT DO ALUNO (156 bytes) - ID removido!
// =======================================================
typedef struct {
    char Nome[64];                // 64 bytes
    unsigned int Matricula;       // 4 bytes (Nova Chave Primária)
    int Emprestimos_Ativos;       // 4 bytes 
    bool Ativo;                   // 1 byte
    char Pad[3];                  // 3 bytes -> Subtotal base: 76 bytes
    
    Emprestimo Historico[MAX_EMPRESTIMOS]; // 5 * 16 = 80 bytes
    // TOTAL: 76 + 80 = 156 bytes exatos (Múltiplo de 4)
} Aluno;

// =======================================================
// 3. STRUCT DO LIVRO (124 bytes) - Estoque adicionado!
// =======================================================
typedef struct {
    unsigned int Id;              // 4 bytes (Representa o Modelo do livro)
    char Titulo[64];              // 64 bytes
    char Autor[48];               // 48 bytes
    int Quantidade;               // 4 bytes (Novo controle de estoque)
    bool Livro_Status;            // 1 byte
    char pad[3];                  // 3 bytes -> Total: 124 bytes exatos (Múltiplo de 4)
} Livros;

// =======================================================
// ASSINATURAS DAS FUNÇÕES DE MENU
// =======================================================
void scan_opcao(int *opcao);
void scan_sub_opcao(int opcao, int *sub_opcao);

#endif