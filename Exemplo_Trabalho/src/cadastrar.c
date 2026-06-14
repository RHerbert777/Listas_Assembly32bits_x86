#include <stdio.h>
#include <stdbool.h>
#include "struct.h"
extern int cadastrar_aluno_asm(Aluno *temp);
#include "cadastrar.h"

Aluno banco_aluno[50];
unsigned int total_alunos = 0;

//fazemos a implementação em c e pasamos o temp para o asembly
//faremos o tratamento dos dados no assembly
void menu_cadastrar_aluno(){
    int c; //variavel de limpeza
    Aluno temp = {0};//temporaria pasada para asm
    
    //?Matricula 
    printf("Digite uma matricula valida que tenha: \n 6 digitos\n");
    scanf("%d", &temp.matricula);

    //?NOME
    printf("Digite o nome do aluno: \n");
    scanf(" %49[^\n]", temp.nome); //% limpa residuos de \n 
    
    //Se por um acaso for digitado mais que 50, limpamos o buffer restante
    while ((c = getchar()) != '\n' && c != EOF); 

    //?ENDEREÇO
    printf("Digite o endereco do aluno: ");
    scanf(" %49[^\n]", temp.endereco);

    while ((c = getchar()) != '\n' && c != EOF); 

    //?TELEFONE
    printf("Digite o telefone do aluno: ");
    scanf(" %11s", temp.telefone);

    while ((c = getchar()) != '\n' && c != EOF); 

    if (cadastrar_aluno_asm(&temp) == 1) {
        banco_aluno[total_alunos] = temp;
        total_alunos++;
        printf("Cadastro realizado com sucesso!\n");
    } else {
        printf("Erro no cadastro, cadastro invalido.\n");
    }

}

void menu_cadastra_livro(){

}