#ifndef SCAN_H
#define SCAN_H
#include <stdbool.h>

typedef struct {
    unsigned int Id;
    char Nome[64];
    unsigned int Matricula;
    int Emprestimos; //numero de emprestimos ativos  
    bool Ativo;//cadastro ativo ou desativo
    char Pad[3];
} Aluno;

typedef struct {
    unsigned int Id;
    char Titulo[64];
    char Autor[48];
    bool Disponivel; //*ideal que começe com disponivel
    bool Livro_Status;
    char pad[2];
}Livros;

typedef struct {
    unsigned int Id_Emprestimo;
    unsigned int Id_Aluno;
    unsigned int Id_Livro;
    int Matricula_Aluno;
    int Tempo_Emprestimo; //Calcula multa apartir de tempos negativos
    bool Emprestimo_Status;
    char Pad[3];
}Emprestimo;



void scan_opcao(int *opcao) ;
void scan_sub_opcao(int opcao, int *sub_opcao) ;


#endif 