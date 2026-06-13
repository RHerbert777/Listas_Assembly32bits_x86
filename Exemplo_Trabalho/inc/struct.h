#ifndef STRUCT_H
#define STRUCT_H
#define MAX 50

typedef enum{
    false,
    true
};

typedef struct {
    unsigned int matricula_aluno;
    int id_livro;
    int data_emprestimo;
    int data_devolucao;
} Emprestimo;

typedef struct {
    unsigned int matricula; //Contador começando com 1, vai incrementando
    char nome[MAX];
    char endereco[MAX];
    char telefone[12];

    Emprestimo emprestimo_aluno[5]; //esprestimos embutido em aluno
} Aluno;

typedef struct{
    int ISBN; //Codigo mundial de identificação de livros 13 digitos
    char nome[MAX];
    char autor[MAX];
    int quantidade;
} Livro;

Aluno alunos[MAX];
Livro qtd[MAX];


#endif