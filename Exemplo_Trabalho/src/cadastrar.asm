section .data
    msg_ERRO    db  "Erro ao cadastrar aluno!", 10, 0
    msg_aluno_existente db  "Aluno Existente",10,0
    msg_nome_invalido db  "Nome invalido",10,0
    fmt_str     db  "%s", 0

section .text
    extern printf
    extern banco_aluno ;exportando as variaveis do c    
    extern total_alunos
   
    global cadastrar_aluno_asm
    global cadastrar_livro
    global cadastrar_emprestimo
    
    ; Tamanho da struct Aluno:
    ; int matricula  = 4 bytes  (offset 0)
    ; char nome[50]  = 50 bytes (offset 4)
    ; char endereço[50] = 50 bytes (offset 54)
    ; char email[50] = 50 bytes (offset 104)
    ; Total          = 154 bytes (offset 154)
%define STRUCT_SIZE  154
%define OFF_MATR     0
%define OFF_NOME     4
%define OFF_ENDR     54
%define OFF_EMAIL    104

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

    ;!MATRICULA ----------
    mov eax, [esi + OFF_MATR] ;eax = temp.matricula

    ;*if matricula compativel 
    cmp eax, 100000 ;Se for letra (0) ou número pequeno, morre aqui.
    jl .ERRO
    cmp eax, 999999 ;Se for muito grande morre aqui
    jg .ERRO
    
    ;*if matricula ja existe 
    mov ecx, [total_alunos] 
    cmp ecx, 0
    je .telefone ;se vazio então pula direto
    
    mov ebx, banco_aluno ;endereço base 
.loop_busca:
    mov edx, [ebx + OFF_MATR]
    cmp eax, edx
    je .aluno_existente ;como tratamos como inteiro fica facil verificar

    add ebx, STRUCT_SIZE ;pula para proximo aluno
    dec ecx
    jnz .loop_busca ;se existe aluno continua

    ;!NOME 
    ;*if existe numeros, nome invalido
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
    ;!TELEFONE

    ;*if usuario digitou letra 

;!ERRO E RETORNOS
.aluno_existe:
    push msg_aluno_existente
    push fmt_str
    call printf
    add esp, 8
    mov eax, 0 ;return 0;
    jmp .ERRO
.nome_invalido:
    push msg_nome_invalido
    push fmt_str
    call printf
    add esp, 8
    mov eax, 0 ;return 0;
    jmp .ERRO
.ERRO:
    push msg_ERRO
    push fmt_str
    call printf
    add  esp, 8
    mov eax, 0 ;cadastro não serve
.fim:
    push msg_sucesso
    push fmt_str
    call printf
    add  esp, 8
    mov eax, 1 ;cadastro serve
    
    pop edi     
    pop esi     
    mov esp, ebp
    pop ebp     
    
    ret
;uma primeira identificação para saber se o livro ja foi cadastrado com o id
;se ja foi cadastrado perguntar se gostaria de cadastrar como novo exemplar
cadastrar_livro:

.fim:
    pop edi     
    pop esi     
    mov esp, ebp
    pop ebp     
    
    ret

cadastrar_emprestimo:

.fim:
    pop edi     
    pop esi     
    mov esp, ebp
    pop ebp     
    
    
