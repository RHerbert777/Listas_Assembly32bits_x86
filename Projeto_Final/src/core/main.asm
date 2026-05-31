%include "Constantes.inc"
%include "structs.inc"

section .data
    ;colocar as msg_main, msg_buscas, msg_cadastro
    
section .bss
    opcao resd 1

section .text
    global main
    
    ; Declarando TODAS as funções externas que moram em outros arquivos
    extern io_print_string, io_read_int
    extern livro_listar, emp_listar
    extern aluno_cadastrar, livro_cadastrar
    extern emprestar_livro, devolver_livro
    extern remover_aluno, remover_livro
    extern salvar_dados, carregar_dados, atualizar_dia

main:
    ; 1. Traz o banco de dados do disco para a RAM antes de tudo!
    ;! call carregar_dados

Menu_loop:
    ;! push msg_main
    ;! call io_print_string
    add esp, 4

    ;! call io_read_int
    mov [opcao], eax
    
    cmp eax, 1
    je Sub_menu_busca
    cmp eax, 2
    je Sub_menu_cadastro
    cmp eax, 3
    je Sub_menu_emprestimo
    cmp eax, 4
    je Sub_menu_remover
    cmp eax, 5
    je Sair_simples
    cmp eax, 0
    je Sair_atualaizar

    jmp Menu_loop

Sub_menu_busca:
    ;! push msg_buscas
    ;! call io_print_string
    add esp, 4

    ;! call io_read_int
    mov [opcao], eax

    cmp eax, 1
    je act_listar_livros
    cmp eax, 2
    je act_listar_emprestimos
    cmp eax, 0
    je Menu_loop
    
    jmp Sub_menu_busca

act_listar_livros:
    ;! call livro_listar
    jmp Sub_menu_busca

act_listar_emprestimos:
    ;! call emp_listar
    jmp Sub_menu_busca

Sub_menu_cadastro:
    ;! push msg_cadastro
    ;! call io_print_string
    add esp, 4

    ;! call io_read_int
    mov [opcao], eax

    cmp eax, 1
    je act_cad_aluno
    cmp eax, 2
    je act_cad_livro
    cmp eax, 0
    je Menu_loop

    jmp Sub_menu_cadastro

act_cad_aluno:
    ;! call aluno_cadastrar
    jmp Sub_menu_cadastro

act_cad_livro:
    ;! call livro_cadastrar
    jmp Sub_menu_cadastro

Sub_menu_emprestimo:
    ;! push msg_emprestimo
    ;! call io_print_string
    add esp, 4
    
    ;! call io_read_int
    mov [opcao], eax
    
    cmp eax, 1
    je act_emprestar
    cmp eax, 2
    je act_devolver
    cmp eax, 0
    je Menu_loop
    
    jmp Sub_menu_emprestimo

act_emprestar:
    ;! call emprestar_livro
    jmp Sub_menu_emprestimo
    
act_devolver:
    ;! call devolver_livro
    jmp Sub_menu_emprestimo

Sub_menu_remover:
    push msg_remover
    ;! call io_print_string
    add esp, 4
    
    ;! call io_read_int
    mov [opcao], eax
    
    cmp eax, 1
    je act_rem_aluno
    cmp eax, 2
    je act_rem_livro
    cmp eax, 0
    je Menu_loop
    
    jmp Sub_menu_remover

act_rem_aluno:
    ;! call remover_aluno
    jmp Sub_menu_remover
    
act_rem_livro:
    ;! call remover_livro
    jmp Sub_menu_remover

Sair_simples:
    ; Salva o estado atual da memória no disco e fecha
    ;! call salvar_dados
    mov eax, 0
    ret

Sair_atualaizar:
    ; PRIMEIRO avança o tempo na RAM, DEPOIS salva tudo no disco
    ;! call atualizar_dia
    ;! call salvar_dados
    mov eax, 0
    ret