#include "cadastrar.h"
#include <string.h>

extern int Verifica_matricula_asm(unsigned int matricula);
extern int Verifica_nome_alu_asm(char* nome);
extern int Verifica_endereco_alu_asm(char* nome);
extern int Verifica_telefone_asm(char* telefone);

extern int Verifica_ISBN_asm(char* ISBN);
extern Livro* Busca_ISBN_asm(char* ISBN);       // Retorna o ponteiro oficial do Livro
extern int Incrementar_estoque_asm(Livro* livro, int quantidade); // Recebe Livro e Qtd

extern int Verifica_nome_autor_asm(char* nome_autor);
extern int Verifica_nome_livro_asm(char* nome_livro);

extern int empres_verif_liv_asm(); //!verificar depois

void menu_cadastrar_aluno(){
    int c; //variavel de limpeza
    int verif = 0;
    Aluno temp = {0};//temporaria pasada para asm
    char buffer_leitura[200];

    //!Verif matricula
    while (1) {
        printf("Digite uma matricula valida (6 digitos): ");
        
        // %u para unsigned
        scanf("%u", &temp.matricula);
        
        while ((c = getchar()) != '\n' && c != EOF); 

        verif = Verifica_matricula_asm(temp.matricula);

        if (verif == 1) {
            printf("[+] Matricula valida e disponivel!\n\n");
            break;
        } 
        else if (verif == 0) {
            printf("[X] Erro: A matricula deve estar entre 100000 e 999999.\n");
        } 
        else if (verif == -1) { 
            printf("[X] Erro: Esta matricula ja esta cadastrada no sistema.\n");
        }
        //!add a saida caso o usuario desejar não cadastrar mais
    }
    
    //!Verifica nome
    while (1) {
        printf("Digite o nome do aluno (49 caracteres): ");
        
        // Lê muito além do nosso limite de 50 para poder pegar o excesso
        fgets(buffer_leitura, 200, stdin);
        
        // Limpeza cirúrgica do \n
        size_t len = strlen(buffer_leitura);
        if (len > 0 && buffer_leitura[len-1] == '\n') {
            buffer_leitura[len-1] = '\0';
        } else {
            while ((c = getchar()) != '\n' && c != EOF);
        }
        
        if (Verifica_nome_alu_asm(buffer_leitura) == 0) {
            printf("[X] Erro: O nome invalido deve conter apenas letras e espacos.\n\n");
            printf("[X] Erro: O nome deve ter no maximo 50 caracteres\n\n");
        }else {
            strcpy(temp.nome, buffer_leitura);
            printf("[+] Nome valido!\n\n");
            break; // Abre a eclusa!
        }
    }

    //!verifica endereço
    while (1) {
        printf("Digite o endereco do aluno: ");
        
        fgets(buffer_leitura, 200, stdin);
        
        // Limpeza cirúrgica do \n
        size_t len = strlen(buffer_leitura);
        if (len > 0 && buffer_leitura[len-1] == '\n') {
            buffer_leitura[len-1] = '\0';
        } else {
            while ((c = getchar()) != '\n' && c != EOF);
        }

        if (Verifica_endereco_alu_asm(buffer_leitura) == 1) {
            strcpy(temp.endereco, buffer_leitura);
            printf("[+] Endereco registrado!\n\n");
            break; // Abre a eclusa!
        } else {
            printf("[X] Erro: O endereco nao pode ficar em branco.\n");
        }
    }

    //!Verifica telefone
    while (1) {
        printf("Digite o telefone, 11 digitos (ex 88999999999): ");
        
        fgets(buffer_leitura, 200, stdin);
        
        size_t len = strlen(buffer_leitura);
        if (len > 0 && buffer_leitura[len-1] == '\n') {
            buffer_leitura[len-1] = '\0';
        } else {
            while ((c = getchar()) != '\n' && c != EOF);
        }

        // Validação cirúrgica no NASM (somente números e tamanho == 11)
        if (Verifica_telefone_asm(buffer_leitura) == 1) {
            strcpy(temp.telefone, buffer_leitura);
            printf("[+] Telefone valido!\n\n");
            break; // Abre a eclusa!
        } else {
            printf("[X] Erro: O telefone deve conter exatamente 11 digitos numericos.\n");
        }
    }
    //flag de aluno ativo
    temp.ativo = 1;

    //garantimos que não existe nenhum buraco
    int vaga_reciclada = -1; // -1 significa que ainda não achamos buracos
    
    for (unsigned int i = 0; i < total_alunos; i++) {
        if (banco_aluno[i].ativo == 0) {
            vaga_reciclada = i;
            break; // Achou uma gaveta vazia! Para o laço imediatamente.
        }
    }

    if (vaga_reciclada != -1) {
        banco_aluno[vaga_reciclada] = temp; // Sobrescreve o buraco
    } else {
        banco_aluno[total_alunos] = temp;   // Coloca no fim da fila
        total_alunos++;                     // Aumenta o tamanho do banco
    }

    printf("\n[+] Cadastro realizado com sucesso!\n");
    PAUSAR_E_LIMPAR();
    
}

void menu_cadastrar_livro() {
    int c; // Variável de limpeza do buffer
    Livro temp = {0}; // Inicialização zerada vital para o ASM!
    char buffer_leitura[200];
    
    //! verifica ISBN valido
    while (1) {
        printf("Digite o ISBN do livro (13 digitos): ");
        fgets(buffer_leitura, 200, stdin);
        
        // Limpeza cirúrgica do \n
        size_t len = strlen(buffer_leitura);
        if (len > 0 && buffer_leitura[len-1] == '\n') {
            buffer_leitura[len-1] = '\0';
        } else {
            while ((c = getchar()) != '\n' && c != EOF);
        }

        // Validação física de tamanho e números no NASM
        if (Verifica_ISBN_asm(buffer_leitura) == 1) {
            strcpy(temp.ISBN, buffer_leitura);
            printf("[+] ISBN com formato valido!\n\n");
            break; // Formato correto, abre a eclusa!
        } else {
            // Mensagem de erro clara para o usuário
            printf("[X] Erro: O ISBN invalido. Certifique-se de digitar exatamente 13 numeros, sem letras ou espacos.\n\n");
        }
    }
    
    //!verificação se livro existe
    Livro *livro_existente = Busca_ISBN_asm(temp.ISBN);

    if (livro_existente != NULL) {
        // O livro já existe!
        printf("\n[!] O ISBN digitado ja existe na biblioteca.\n");
        printf("Deseja adicionar mais unidades ao estoque existente? (1-Sim / 0-Nao): ");
        
        int opcao;
        scanf("%d", &opcao);
        while ((c = getchar()) != '\n' && c != EOF); // Limpa o buffer

        if (opcao == 1) {
            int qtd;
            
            // Eclusa da quantidade adicional
            while (1) { 
                printf("Digite a quantidade de novas unidades (minimo 1): ");
                
                // Leitura segura do scanf
                if (scanf("%d", &qtd) == 1) {
                    
                    while ((c = getchar()) != '\n' && c != EOF); // Limpa o buffer
                    
                    // A sua regra de validação: tem que ser 1 ou mais!
                    if (qtd >= 1) { 
                        
                        // O NASM vai direto no endereço de memória e soma a quantidade
                        Incrementar_estoque_asm(livro_existente, qtd);
                        printf("[+] Estoque atualizado com sucesso!\n");
                        
                        break; // Abre a eclusa e encerra a atualização
                        
                    } else {
                        printf("[-] Erro: Voce deve adicionar pelo menos 1 unidade ao estoque.\n\n");
                    }
                    
                } else {
                    printf("[-] Erro: Entrada invalida. Digite apenas numeros inteiros.\n\n");
                    while ((c = getchar()) != '\n' && c != EOF); // Limpa as letras do buffer
                }
            }

        } else {
            printf("[X] Atualizacao de estoque cancelada.\n");
        }

        // DESTRÓI A EXECUÇÃO AQUI: Como o livro já existe, não podemos cadastrar um novo.
        PAUSAR_E_LIMPAR();
        return; // Sai da função menu_cadastrar_livro() e volta pro menu principal!
    }
    
    //! NOME DO LIVRO
    while (1) {
        printf("Digite o titulo do livro (49 caracteres): ");
        fgets(buffer_leitura, 200, stdin);
        
        // Limpeza cirúrgica do \n
        size_t len = strlen(buffer_leitura);
        if (len > 0 && buffer_leitura[len-1] == '\n') {
            buffer_leitura[len-1] = '\0';
        } else {
            while ((c = getchar()) != '\n' && c != EOF);
        }

        // O NASM agora faz o teste duplo (Tamanho <= 49 e Caracteres Válidos)
        if (Verifica_nome_livro_asm(buffer_leitura) == 1) {
            printf("[+] Titulo valido!\n\n");
            
            // Só copia para a struct oficial após o NASM dar o "OK"
            strcpy(temp.nome, buffer_leitura); // (Substitua temp.titulo pelo nome correto na sua struct)
            break; // Abre a eclusa!
        } else {
            printf("[X] Erro: Titulo invalido. Verifique se nao esta em branco, se passou de 49 letras ou se contem caracteres invalidos.\n\n");
        }
    }
    
    while (1) {
        printf("Digite o nome do autor (49 caracteres): ");
        fgets(buffer_leitura, 200, stdin);
        
        // Limpeza cirúrgica do \n
        size_t len = strlen(buffer_leitura);
        if (len > 0 && buffer_leitura[len-1] == '\n') {
            buffer_leitura[len-1] = '\0';
        } else {
            while ((c = getchar()) != '\n' && c != EOF);
        }

        // O NASM faz a auditoria do autor
        if (Verifica_nome_autor_asm(buffer_leitura) == 1) {
            printf("[+] Autor valido!\n\n");
            strcpy(temp.autor, buffer_leitura); // (Substitua temp.autor pelo nome correto na sua struct)
            
            break; // Abre a eclusa!
        } else {
            printf("[X] Erro: Autor invalido. Verifique se nao esta em branco, se passou de 49 letras ou se contem caracteres invalidos.\n\n");
        }
    }

    while (1) {
        printf("Digite a quantidade inicial em estoque: ");
        
        int qtd_digitada; // O nosso "Intermediário" com sinal (aceita negativos)

        // Lê para o intermediário usando %d
        if (scanf("%d", &qtd_digitada) == 1) {
            
            while ((c = getchar()) != '\n' && c != EOF); 
            
            // Como qtd_digitada é um 'int' normal, o teste funciona perfeitamente!
            if (qtd_digitada >= 0) {
                
                // Passou no teste! Agora copiamos de forma segura para a struct
                temp.quantidade = (unsigned int)qtd_digitada; 
                
                printf("[+] Quantidade registrada!\n\n");
                break; 
            } else {
                printf("[X] Erro: A quantidade nao pode ser negativa.\n\n");
            }
            
        } else {
            printf("[X] Erro: Entrada invalida. Digite apenas numeros inteiros.\n\n");
            while ((c = getchar()) != '\n' && c != EOF); 
        }
    }

    temp.ativo = 1;
    int vaga_reciclada = -1;

    for (unsigned int i = 0; i < total_livros; i++) {
        if (banco_livro[i].ativo == 0) {
            vaga_reciclada = i;
            break;
        }
    }

    if (vaga_reciclada != -1) {
        banco_livro[vaga_reciclada] = temp;
        printf("\n[+] Livro inedito cadastrado com sucesso!\n");
        PAUSAR_E_LIMPAR();
    } else {
        banco_livro[total_livros] = temp;
        total_livros++;
        printf("\n[+] Livro inedito cadastrado com sucesso!\n");
        PAUSAR_E_LIMPAR();
    }  
}

//ISBN verifica se existe livro com essa ISBN e quantidade > 0 
//se sim setamos a data de entrega e data de devolução em emprestimos e alumo recebe o ponteiro para emprestimos e emprestimos
//recebe o ponteiro para o ISBN do livro 
void menu_emprestimos() {
    int c;
    char buffer_leitura[200];

    Aluno temp_aluno = {0};
    //Livro temp_livro = {0};
    
    Aluno *aluno_apontado = NULL;
    Livro *livro_apontado = NULL;

    //! 1. BUSCA DO ALUNO E VALIDAÇÃO DE LIMITE
    printf("Digite a matricula do aluno: \n");
    scanf("%d", &temp_aluno.matricula);
    while ((c = getchar()) != '\n' && c != EOF); 

    aluno_apontado = buscar_aluno_por_matricula_asm(temp_aluno.matricula);
    
    if (aluno_apontado == NULL) {
        printf("ERRO! Aluno nao encontrado.\n");
        PAUSAR_E_LIMPAR();
        return; 
    }

    if (aluno_apontado->qtd_emprestimos >= 5) {
        printf("ERRO! Aluno ja atingiu o limite maximo de 5 livros alugados.\n");
        PAUSAR_E_LIMPAR();  
        return;
    }
    
    //! 2. BUSCA DO LIVRO E ESTOQUE
    while (1) {
        printf("Digite o ISBN do livro: ");
        fgets(buffer_leitura, 200, stdin);
        
        // Limpeza cirúrgica do \n
        size_t len = strlen(buffer_leitura);
        if (len > 0 && buffer_leitura[len-1] == '\n') {
            buffer_leitura[len-1] = '\0';
        } else {
            while ((c = getchar()) != '\n' && c != EOF);
        }

        // O nosso "Leão de Chácara": Garante que são exatos 13 números e nada de letras!
        if (Verifica_ISBN_asm(buffer_leitura) == 1) {
            break; // Formato perfeito! Abre a eclusa para buscar.
        } else {
            printf("[-] Erro: ISBN invalido. Digite apenas 13 numeros.\n");
        }
    }
    livro_apontado = buscar_livro_por_isbn_asm(buffer_leitura);

    if (livro_apontado == NULL || livro_apontado->quantidade == 0) {
        printf("[-] ERRO! Livro nao encontrado ou estoque esgotado.\n");
        PAUSAR_E_LIMPAR();
        return; // Aborta o empréstimo
    }

    //! 3. EFETIVANDO O EMPRÉSTIMO (A costura com reciclagem)
    //busca vaga livre
    int vaga_reciclada = -1; 
    for (unsigned int i = 0; i < total_emprestimos_gerais; i++) {
        if (banco_emprestimo[i].ativo == 0) {
            vaga_reciclada = i;
            break;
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
    
while (1) {
        printf("Digite a data de emprestimo (dd/mm/aaaa): ");
        fgets(buffer_leitura, 200, stdin);
        
        // Limpeza do \n
        size_t len = strlen(buffer_leitura);
        if (len > 0 && buffer_leitura[len-1] == '\n') {
            buffer_leitura[len-1] = '\0';
        } else {
            while ((c = getchar()) != '\n' && c != EOF);
        }

        if (Verifica_data_asm(buffer_leitura) == 1) {
            strcpy(banco_emprestimo[n].data_emprestimo, buffer_leitura);
            break; 
        } else {
            printf("[-] Erro: Formato invalido. Use exatamente dd/mm/aaaa.\n");
        }
    }

    // =========================================================
    // ECLUSÃO DA DATA DE DEVOLUÇÃO
    // =========================================================
    while (1) {
        printf("Digite a data de devolucao (dd/mm/aaaa): ");
        fgets(buffer_leitura, 200, stdin);
        
        // Limpeza do \n
        size_t len = strlen(buffer_leitura);
        if (len > 0 && buffer_leitura[len-1] == '\n') {
            buffer_leitura[len-1] = '\0';
        } else {
            while ((c = getchar()) != '\n' && c != EOF);
        }

        if (Verifica_data_asm(buffer_leitura) == 1) {
            strcpy(banco_emprestimo[n].data_devolucao, buffer_leitura);
            break; 
        } else {
            printf("[-] Erro: Formato invalido. Use exatamente dd/mm/aaaa.\n");
        }
    }
    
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
        printf("\n[+] Emprestimo realizado com sucesso!\n");
        PAUSAR_E_LIMPAR();
    } else {
        printf("\n[+] Emprestimo realizado com sucesso!\n");
        PAUSAR_E_LIMPAR();
    }
}
