%include "struct.inc"

section .data
    fmt_str     db  "%s", 0
    msg_sucesso db  "cadastrado realizado - [asm]", 10, 0
    msg_ERRO    db  "Erro ao cadastrar aluno!", 10, 0

section .text
    extern printf
    extern banco_livro
    extern total_livros

    ; Exportando os rótulos para outros arquivos usarem
    global erro_global
    global sucesso_global
    global buscar_livro_por_isbn_asm
    global validar_char
erro_global:
    push fmt_str
    call printf
    add esp, 8
    
    mov eax, 0          ; Retorna 0 para o C
    jmp epilogo_comum


sucesso_global:
    push msg_sucesso
    push fmt_str
    call printf
    add esp, 8
    
    mov eax, 1          ; Retorna 1 para o C

epilogo_comum:
    pop ebx 
    pop edi     
    pop esi
      
    mov esp, ebp
    pop ebp     
    ret
;Espera o ponteiro base da struct em edi + off do char
validar_char:
    mov al, byte [edi] ;puxamos 1byte uma letra

    cmp al, 0 
    je .char_ok ;se chagamos no final então o nome esta ok

    ;É espaço?
    cmp al, ' '
    je .proxima_letra

    ;É menor que 'A' (65) ? 
    cmp al, 'A'                 
    jl .char_invalido

    cmp al, 'Z'
    jle .proxima_letra

    ;É menor que 'a' (97)?
    cmp al, 'a'
    jl .char_invalido

    cmp al, 'z'
    jle .proxima_letra

    jmp .char_invalido ;maior que z

.proxima_letra:
    inc edi ;incrementa ponteiro
    jmp .loop_valida_nome

.char_ok:
    mov eax, 1
    ret

.char_invalido:
    mov eax, 0
    ret
; ideia base, implementamos a busca de string da biblioteca do c
; recebe o livro temporario que queremos verificar em ESI
; retorna o ponteiro para o livro encontrado ou 0 se não existe esse livro
;! vamos reaproveitar em buscas e listagem de livros
buscar_livro_por_isbn_asm:
    ;proteger a pilha
    push ebx
    push ecx
    push edx

    mov edx, [total_livros]
    cmp edx, 0
    je .nao_encontrado ;se banco vazio não encontrado

    mov ebx, banco_livro

.loop_varredura_banco:
    mov ecx, 0

.loop_compara_letras:
    mov al, byte [esi + ecx] ;temp
    mov ah, byte [ebx + ecx] ;banco

    cmp al, ah
    jne .proximo_livro
    
    inc ecx
    cmp ecx, 13
    jne .loop_compara_letras

    mov eax, ebx
    jmp .fim_busca ;livro achado

.proximo_livro:
    add ebx, LIVRO_SIZE
    dec edx
    jnz .loop_varredura_banco
.nao_encontrado:
    mov eax, 0
.fim_busca:
    pop edx ;devolve pilha
    pop ecx
    pop ebx
    ret