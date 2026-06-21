#ifndef STRUCT_H
#define STRUCT_H
#define MAX 50

typedef struct{
    //Codigo mundial de identificação de livros 13 digitos
    unsigned int ativo;
    char ISBN[14]; //* tratar como char ja que um int cabe no maximo 10 numeros
    char nome[MAX];
    char autor[MAX];
    unsigned int quantidade;
} Livro;

typedef struct {
    unsigned int ativo;
    Livro *livro_alugado;             //ponteiro para livro
    //dados do emprestimo
    char data_emprestimo[11];
    char data_devolucao[11];
} Emprestimo;

typedef struct {
    unsigned int ativo;
    unsigned int matricula; //Contador começando com 1, vai incrementando
    char nome[MAX];
    char endereco[MAX];
    char telefone[12];

    unsigned int qtd_emprestimos; //informa quanto emprestimos ativos aluno possui
    Emprestimo *emprestimo_aluno[5]; //ponteiros de emprestimos
} Aluno;

extern Aluno banco_aluno[50];
extern unsigned int total_alunos;

extern Livro banco_livro[50];
extern unsigned int total_livros;

extern Emprestimo banco_emprestimo[250]; // 50 alunos * 5 emprestimos maximos
extern unsigned int total_emprestimos_gerais;

#endif