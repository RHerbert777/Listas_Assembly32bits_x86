%include "structs.inc" 

section .data
    msg_mat_invalida db "Matricula invalida (deve ter 6 digitos) - [asm]", 10, 0
    msg_aluno_existente db  "Aluno Existente - [asm]",10,0
    msg_nome_invalido db  "Nome invalido - [asm]",10,0
    msg_tel_invalido db "telefone invalido - [asm]",10,0
    fmt_str     db  "%s", 0

section .text
    extern printf
    extern banco_aluno ;exportando as variaveis do c    
    extern total_alunos
    
    ;funçoes padroes de erro e sucesso
    extern erro_global
    extern sucesso_global

    global cadastrar_aluno_asm
    global cadastrar_livro
    global cadastrar_emprestimo
    
;retorna true 1 se o temporario é posivel ser cadastrado
;levamos em consideração que pode existir alguem com o mesmo nome porem com matricula diferente
;levamos em conta que alguem pode morar no mesmo endereço que outra pessoa
cadastrar_aluno_asm:
    push ebp
    mov  ebp, esp
    push esi
    push edi
    push ebx
    
    mov esi, [ebp + 8] ;ponteiro de temp

    ;?MATRICULA ----------
    mov eax, [esi + OFF_MATR] ;eax = temp.matricula

    ;*if matricula compativel 
    cmp eax, 100000 ;Se for letra (0) ou número pequeno, morre aqui.
    jl erro_global
    cmp eax, 999999 ;Se for muito grande morre aqui
    jg erro_global
    
    ;*if matricula ja existe 
    mov ecx, [total_alunos] 
    cmp ecx, 0
    je .gambiara 
    
    mov ebx, banco_aluno ;endereço base 
.loop_busca:
    mov edx, [ebx + OFF_MATR]
    cmp eax, edx
    je .aluno_existe ;como tratamos como inteiro fica facil verificar

    add ebx, STRUCT_SIZE ;pula para proximo aluno
    dec ecx
    jnz .loop_busca ;se existe aluno continua

    ;?NOME ----------
    ;*if existe numeros, nome invalido
.gambiara:
    mov edi, esi
    add edi, OFF_NOME

.loop_valida_nome:
    mov al, byte [edi] ;puxamos 1byte uma letra

    cmp al, 0 
    je .nome_ok ;se chagamos no final então o nome esta ok

    ;É espaço?
    cmp al, ' '
    je .proxima_letra

    ;É menor que 'A' (65) ? 
    cmp al, 'A'                 
    jl .nome_invalido

    cmp al, 'Z'
    jle .proxima_letra

    ;É menor que 'a' (97)?
    cmp al, 'a'
    jl .nome_invalido

    cmp al, 'z'
    jle .proxima_letra

    jmp .nome_invalido ;maior que z

.proxima_letra:
    inc edi ;incrementa ponteiro
    jmp .loop_valida_nome
.nome_ok: 
    ;?TELEFONE ---------------

    ;*if usuario digitou letra 
    mov edi, esi ;endereço base
    add edi, OFF_TELEFONE
.loop_valida_telefone:
    mov al, byte [edi]

    cmp al, 0
    je .telefone_ok

    cmp al, '0'
    jl .telefone_invalido

    cmp al, '9'
    jg .telefone_invalido

    inc edi
    jmp .loop_valida_telefone
.telefone_ok:
    jmp sucesso_global ;função externa

;*ERRO E RETORNOS
.matricula_invalida:
    push msg_mat_invalida
    jmp erro_global
.aluno_existe:
    push msg_aluno_existente
    jmp erro_global
.nome_invalido:
    push msg_nome_invalido
    jmp erro_global 
.telefone_invalido:
    push msg_tel_invalido
    jmp erro_global

;uma primeira identificação para saber se o livro ja foi cadastrado com o id
;se ja foi cadastrado perguntar se gostaria de cadastrar como novo exemplar
cadastrar_livro:
