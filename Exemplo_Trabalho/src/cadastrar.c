#include <stdio.h>
#include <stdbool.h>
#include "cadastrar.h"

extern int    cadastrar_aluno_asm(Aluno *temp);
extern int    cadastrar_livro_asm(Livro *temp);
extern Aluno* empres_verif_alu_asm(unsigned int matricula);
extern Livro* empres_verif_liv_asm(char* isbn);

//fazemos a implementação em c e pasamos o temp para o asembly
//faremos o tratamento dos dados no assembly
void menu_cadastrar_aluno(){
    printf("\e[H\e[2J");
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

void menu_cadastrar_livro() {
    printf("\e[H\e[2J");
    int c; // Variável de limpeza do buffer
    Livro temp = {0}; // Inicialização zerada vital para o ASM!
    
    //! ISBN
    printf("Digite o ISBN do livro (13 digitos): \n");
    scanf(" %13s", temp.ISBN);
    while ((c = getchar()) != '\n' && c != EOF); 

    //! NOME DO LIVRO
    printf("Digite o nome do livro: \n");
    scanf(" %49[^\n]", temp.nome); 
    while ((c = getchar()) != '\n' && c != EOF); 

    //! AUTOR
    printf("Digite o nome do autor: \n");
    scanf(" %49[^\n]", temp.autor);
    while ((c = getchar()) != '\n' && c != EOF); 

    //! QUANTIDADE
    printf("Digite a quantidade em estoque: \n");
    scanf("%d", &temp.quantidade);
    while ((c = getchar()) != '\n' && c != EOF); 

    // Envia para o "cão de guarda" do Assembly
    if (cadastrar_livro_asm(&temp) == 1) {
        banco_livro[total_livros] = temp;
        total_livros++;
        printf("Livro cadastrado com sucesso!\n");
    } else {
        printf("Erro no cadastro, cadastro invalido.\n");
    }
}
// Função que o Assembly vai chamar
int confirmar_atualizacao() {
    int resp, c;
    printf("\n[!] O ISBN digitado ja existe na biblioteca.\n");
    printf("Deseja adicionar as novas unidades ao estoque existente? (1-Sim / 0-Nao): ");
    scanf("%d", &resp);
    
    // Limpeza padrão do buffer
    while ((c = getchar()) != '\n' && c != EOF);
    
    return (resp == 1) ? 1 : 0;
}
//ISBN verifica se existe livro com essa ISBN e quantidade > 0 
//se sim setamos a data de entrega e data de devolução em emprestimos e alumo recebe o ponteiro para emprestimos e emprestimos
//recebe o ponteiro para o ISBN do livro 
void menu_emprestimos() {
    int c;
    Aluno temp_aluno = {0};
    Livro temp_livro = {0};
    
    Aluno *aluno_apontado = NULL;
    Livro *livro_apontado = NULL;

    //! 1. BUSCA DO ALUNO E VALIDAÇÃO DE LIMITE
    printf("Digite a matricula do aluno: \n");
    scanf("%d", &temp_aluno.matricula);
    while ((c = getchar()) != '\n' && c != EOF); 

    aluno_apontado = empres_verif_alu_asm(temp_aluno.matricula);
    
    if (aluno_apontado == NULL) {
        printf("ERRO! Aluno nao encontrado.\n");
        return; 
    }

    if (aluno_apontado->qtd_emprestimos >= 5) {
        printf("ERRO! Aluno ja atingiu o limite maximo de 5 livros alugados.\n");
        return;
    }
    
    //! 2. BUSCA DO LIVRO E ESTOQUE
    printf("Digite o ISBN do livro: \n");
    scanf(" %13s", temp_livro.ISBN);
    while ((c = getchar()) != '\n' && c != EOF); 

    livro_apontado = empres_verif_liv_asm(temp_livro.ISBN);

    if (livro_apontado == NULL || livro_apontado->quantidade == 0) {
        printf("ERRO! Livro nao encontrado ou estoque esgotado.\n");
        return; 
    }

    //! 3. EFETIVANDO O EMPRÉSTIMO (A costura)
    int n = total_emprestimos_gerais; // Posição livre no banco central

    // A. O Empréstimo ganha o ponteiro do Livro
    banco_emprestimo[n].livro_alugado = livro_apontado;
    
    printf("Digite a data de emprestimo (dd/mm/aaaa): ");
    scanf(" %10s", banco_emprestimo[n].data_emprestimo);
    while ((c = getchar()) != '\n' && c != EOF); 

    printf("Digite a data de devolucao (dd/mm/aaaa): ");
    scanf(" %10s", banco_emprestimo[n].data_devolucao);
    while ((c = getchar()) != '\n' && c != EOF); 

    // B. O Aluno ganha o ponteiro do Empréstimo
    int indice_livre_do_aluno = aluno_apontado->qtd_emprestimos;
    aluno_apontado->emprestimo_aluno[indice_livre_do_aluno] = &banco_emprestimo[n];

    // C. Atualiza os números gerais
    aluno_apontado->qtd_emprestimos++;
    total_emprestimos_gerais++;
    livro_apontado->quantidade--; 

    printf("Emprestimo realizado com sucesso!\n");
}
