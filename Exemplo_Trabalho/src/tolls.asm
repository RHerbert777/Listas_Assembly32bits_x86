%include "struct_asm.inc"

section .text
    global validar_char
    

;Função espera em esi o char que gostariamos de verificar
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