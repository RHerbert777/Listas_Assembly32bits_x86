#include <stdio.h>
#include <stdbool.h>
#include "cadastrar.h"

extern int    cadastrar_aluno_asm(Aluno *temp);
extern int    cadastrar_livro_asm(Livro *temp);
extern Aluno* buscar_aluno_por_matricula_asm(unsigned int matricula);
extern Livro* buscar_livro_por_isbn_asm(char* isbn);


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
    scanf(" %49[^\n]", temp.nome); //limpa residuos de \n 
    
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

    //flag de aluno ativo
    temp.ativo = 1;

    //garantimos que não existe nenhum buraco
    if (cadastrar_aluno_asm(&temp) == 1) {
        int vaga_reciclada = -1; // -1 significa que ainda não achamos buracos
        for (unsigned int i = 0; i < total_alunos; i++) {
            if (banco_aluno[i].ativo == 0) {
                vaga_reciclada = i;
                break; // Achou uma gaveta vazia! Para o laço imediatamente.
            }
        }

        if (vaga_reciclada != -1) {
            banco_aluno[vaga_reciclada] = temp;
            printf("\n[+] Cadastro realizado com sucesso!\n");
        } else {
            banco_aluno[total_alunos] = temp;
            total_alunos++;
            printf("\n[+] Cadastro realizado com sucesso!\n");
        }
    } else {
        printf("\n[-] Erro no cadastro.\n");
    }

}

void menu_cadastrar_livro() {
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

    temp.ativo = 1;

    int status = cadastrar_livro_asm(&temp);

    if (status == 1) {
        int vaga_reciclada = -1;

        for (unsigned int i = 0; i < total_livros; i++) {
            if (banco_livro[i].ativo == 0) {
                vaga_reciclada = i;
                break;
            }
        }

        if (vaga_reciclada != -1) {
            banco_livro[vaga_reciclada] = temp;
            printf("\n[+] Livro inedito cadastrado com sucesso! (Vaga reciclada)\n");
        } else {
            banco_livro[total_livros] = temp;
            total_livros++;
            printf("\n[+] Livro inedito cadastrado com sucesso! (Nova vaga)\n");
        }

    } 
    else if (status == 3) {
        // CÓDIGO 3: Livro já existia e o usuário quis somar o estoque.
        // O Assembly já fez o 'add [eax + OFF_QUANT], ecx' lá na RAM!
        printf("\n[+] Estoque do livro atualizado com sucesso!\n");
    } 
    else {
        // CÓDIGO 0: Erro, ISBN inválido, ou usuário cancelou.
        printf("\n[-] Erro no cadastro ou operacao cancelada.\n");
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

    aluno_apontado = buscar_aluno_por_matricula_asm(temp_aluno.matricula);
    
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

    livro_apontado = buscar_livro_por_isbn_asm(temp_livro.ISBN);

    if (livro_apontado == NULL || livro_apontado->quantidade == 0) {
        printf("ERRO! Livro nao encontrado ou estoque esgotado.\n");
        return; 
    }

    //! 3. EFETIVANDO O EMPRÉSTIMO (A costura com reciclagem)
    
    // A. Caça por uma ficha morta (vaga livre) no banco central
    int vaga_reciclada = -1; 
    for (unsigned int i = 0; i < total_emprestimos_gerais; i++) {
        if (banco_emprestimo[i].ativo == 0) {
            vaga_reciclada = i;
            break; // Achou uma vaga reciclada!
        }
    }

    // Define a posição final 'n'
    int n;
    if (vaga_reciclada != -1) {
        n = vaga_reciclada; // Usa o buraco
    } else {
        n = total_emprestimos_gerais; // Cria uma nova no fim
        total_emprestimos_gerais++;   // Expande o tamanho do banco
    }

    // O Empréstimo ganha a flag ATIVA e o ponteiro do Livro
    banco_emprestimo[n].ativo = 1; 
    banco_emprestimo[n].livro_alugado = livro_apontado;
    
    printf("Digite a data de emprestimo (dd/mm/aaaa): ");
    scanf(" %10s", banco_emprestimo[n].data_emprestimo);
    while ((c = getchar()) != '\n' && c != EOF); 

    printf("Digite a data de devolucao (dd/mm/aaaa): ");
    scanf(" %10s", banco_emprestimo[n].data_devolucao);
    while ((c = getchar()) != '\n' && c != EOF); 

    //Caça a primeira gaveta VAZIA na mochila do aluno
    for (int i = 0; i < 5; i++) {
        if (aluno_apontado->emprestimo_aluno[i] == NULL) {
            aluno_apontado->emprestimo_aluno[i] = &banco_emprestimo[n];
            break; // Guardou o ponteiro, finaliza o laço
        }
    }

    // Atualiza os números gerais e estoques
    aluno_apontado->qtd_emprestimos++;
    livro_apontado->quantidade--; 

    if (vaga_reciclada != -1) {
        printf("\n[+] Emprestimo realizado com sucesso! (Memoria reciclada)\n");
    } else {
        printf("\n[+] Emprestimo realizado com sucesso! (Nova ficha)\n");
    }
}
