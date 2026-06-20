%include "struct_asm.inc"

section .data
    msg_sucesso db  "cadastrado realizado - [asm]", 10, 0
    msg_ERRO    db  "Erro ao cadastrar aluno!", 10, 0

section .text
    extern printf
    extern banco_livro
    extern total_livros

    ; Exportando os rótulos para outros arquivos usarem
    global buscar_livro_por_isbn_asm
    global validar_char
;! oq a função espera?
validar_char:
    enter 0,0
    push edi
.loop_letras:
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
    jmp .loop_letras

.char_ok:
    mov eax, 1
    jmp .fim

.char_invalido:
    mov eax, 0
.fim:
    pop edi
    leave
    ret
; ideia base, implementamos a busca de string da biblioteca do c
; recebe o livro temporario que queremos verificar em ESI
; retorna o ponteiro para o livro encontrado ou 0 se não existe esse livro
;! vamos reaproveitar em buscas e listagem de livros
buscar_livro_por_isbn_asm:
    enter 0,0
    push ebx
    push ecx
    push edx
    push esi
    
    mov esi, [ebp + 8] ;ponteiro base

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
    pop esi
    pop edx 
    pop ecx
    pop ebx
    leave
    ret