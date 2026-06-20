%include "struct_asm.inc" 

section .data
    ;mensagens alunos
    msg_mat_invalida    db "Matricula invalida (deve ter 6 digitos) - [asm]", 10, 0
    msg_aluno_existente db "Aluno Existente - [asm]",10,0
    msg_nome_invalido   db "Nome invalido - [asm]",10,0
    msg_tel_invalido    db "telefone invalido - [asm]",10,0
    msg_cadas_ok        db "Cadastro aluno OK - [asm]",10,0
    msg_cancelar        db "Alteraçoes canceladas - [asm]",10,0
    ;mensagens livros
    msg_isbn_invalido   db "ISNB invalido - [asm]",10,0
    msg_cadas_livr_ok   db "Cadastro livro OK - [asm]",10,0
    msg_sucesso_QTD     db "Quantidade atualizada com sucesso - [asm]",10,0
section .text
    extern printf
    extern banco_aluno ;exportando as variaveis do c    
    extern total_alunos
    extern banco_livro
    extern total_livros
    
    extern validar_char

    ;função de busca de livro apartir de string no banco
    extern buscar_livro_por_isbn_asm
    extern confirmar_atualizacao

    global cadastrar_aluno_asm
    global cadastrar_livro_asm
    global empres_verif_alu_asm
    global empres_verif_liv_asm
;retorna true 1 se o temporario é posivel ser cadastrado
;levamos em consideração que pode existir alguem com o mesmo nome porem com matricula diferente
;levamos em conta que alguem pode morar no mesmo endereço que outra pessoa
cadastrar_aluno_asm:
    enter 0,0
    push esi
    push edi
    push ebx
    
    mov esi, [ebp + 8] ;ponteiro de temp

    ;?MATRICULA ----------
    mov eax, [esi + OFF_MATR] ;eax = temp.matricula

    ;*if matricula compativel 
    cmp eax, 100000 ;Se for letra (0) ou número pequeno, morre aqui.
    jl .matricula_invalida
    cmp eax, 999999 ;Se for muito grande morre aqui
    jg .matricula_invalida
    
    ;*if matricula ja existe 
    mov ecx, [total_alunos] 
    cmp ecx, 0
    je .gambiara 
    
    mov ebx, banco_aluno ;endereço base 
.loop_busca:
    mov edx, [ebx + OFF_MATR]
    cmp eax, edx
    je .aluno_existe ;como tratamos como inteiro fica facil verificar

    add ebx, ALUNO_SIZE ;pula para proximo aluno
    dec ecx
    jnz .loop_busca ;se existe aluno continua

    ;?NOME ----------
    ;*if existe numeros, nome invalido
.gambiara:
    mov edi, esi     ;parte esencial para a nossa função
    add edi, OFF_NOME

    call validar_char

    ;*if nome valido continue
    cmp eax, 1
    jne .nome_invalido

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
    mov eax, 1
    
    jmp .fim;função externa

;*ERRO E RETORNOS
.matricula_invalida:
    push msg_mat_invalida
    call printf
    add esp, 4
    mov eax, 0
    
    jmp .fim
.aluno_existe:
    push msg_aluno_existente
    call printf
    add esp, 4
    mov eax, 0
    jmp .fim

.nome_invalido:
    push msg_nome_invalido
    call printf
    add esp, 4
    mov eax, 0
    
    jmp .fim
.telefone_invalido:
    push msg_tel_invalido
    call printf
    add esp, 4
    mov eax, 0
    
    jmp .fim
.ERRO_COMUM:
    mov eax, 0
.fim:
    pop ebx
    pop edi
    pop esi

    leave
    ret

;uma primeira identificação para saber se o livro ja foi cadastrado com o id
;se ja foi cadastrado perguntar se gostaria de cadastrar como novo exemplar
cadastrar_livro_asm:
    enter 0,0
    push esi
    push edi
    push ebx
    
    mov esi, [ebp + 8]

    ;!ISBN
    ;*if é somente Numeros? continua 
    ;* if passou os 13 numeros? continua
    mov edi, esi ; EDI aponta para temp.ISBN (Offset 0)
    mov ecx, 0 
.loop_valida_isbn:

    mov al, byte [edi + ecx] ;ecx como deslocamento
    
    cmp al, 0
    je .verifica_tamanho ; chegou a zero verificar tamanho

    cmp al, '0'
    jl .isbn_invalido

    cmp al, '9'
    jg .isbn_invalido

    inc ecx ;se passou nos filtros é um numero valido

    cmp ecx, 14
    jge .isbn_invalido

    jmp .loop_valida_isbn ;proxima posição

.verifica_tamanho:
    cmp ecx, 13
    jne .isbn_invalido 
    ;* if existe esse ISBN? jmp para fim, incrementa no quantidade
    ;! ALGORITIMO DE ESTOQUE

    push esi
    call buscar_livro_por_isbn_asm
    add esp, 4

    cmp eax, 0
    je .novo_livro
    
    push eax

    call confirmar_atualizacao
    
    cmp eax, 1
    jne  .fim_cancela

    pop eax

    mov ecx, [esi + OFF_QUANT] 
    add [eax + OFF_QUANT], ecx

    mov eax, 3
    push msg_sucesso_QTD
    call printf
    add esp, 4
    jmp .fim

.novo_livro:
    ;*if nome é valido?
    mov edi, esi     ;parte esencial para a nossa função
    add edi, OFF_NOME_LVR

    call validar_char

    cmp eax, 1
    jne .nome_invalido ;if não for letra 

    ;*if o autor é valido?
    mov edi, esi
    add edi, OFF_AUTOR

    push esi
    call validar_char
    pop esi

    cmp eax, 1
    jne .nome_invalido ;reaproveitando a logica para não criar uma mensagem para o autor
    
    jmp .fim_sucesso

;!ERROS / RETORNOS
.isbn_invalido:
    push msg_isbn_invalido
    call printf
    add esp, 4
    mov eax, 0
    
    jmp .fim
.nome_invalido:
    push msg_nome_invalido
    call printf
    add esp, 4
    
    mov eax, 0
    jmp .fim

.fim_sucesso:
    push msg_cadas_livr_ok
    call printf
    add esp, 4

    mov eax, 1
    jmp .fim
.fim_cancela:
    pop eax
    push msg_cancelar
    call printf
    add esp, 4
    
    mov eax, 2
.fim:
    pop ebx
    pop edi
    pop esi
    leave
    ret

empres_verif_alu_asm:
    enter 0,0
    push ebx

    mov eax, [ebp + 8]
    
    ;*if matricula compativel 
    cmp eax, 100000 ;Se for letra (0) ou número pequeno, morre aqui.
    jl .fim
    cmp eax, 999999 ;Se for muito grande morre aqui
    jg .fim

    mov edx, [total_alunos] ;total
    cmp edx, 0
    je .nao_encontrado ;if banco vazio

    mov ebx, banco_aluno

.loop_busca_aluno:
    mov ecx, [ebx + OFF_MATR]

    cmp eax, ecx ;é a matricula que o C pediu?
    je .encontrado

    add ebx, ALUNO_SIZE
    dec edx
    jnz .loop_busca_aluno
.nao_encontrado:
    ; Varreu tudo e não achou
    mov eax, 0 ;return 0            
    jmp .fim

.encontrado:
    mov eax, ebx ; Retorna o PONTEIRO BASE do aluno no EAX
    
.fim:
    ; --- EPÍLOGO ---
    pop ebx
    leave
    ret

empres_verif_liv_asm:
    enter 0,0
    push esi
    
    mov esi, [ebp + 8]

    push esi
    call buscar_livro_por_isbn_asm
    add esp,8
    ;if eax = 0 não encontrado
    ;if encontrado retornamos pois eax tem o ponteiro para o livro

    pop esi
    leave
    ret
