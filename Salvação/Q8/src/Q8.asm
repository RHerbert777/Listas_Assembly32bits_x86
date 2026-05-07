section .data
    matriz dw 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17
    P_MAIOR db "O maior numero eh: %d",10,0
    P_POSIÇÂO db "Coluna: %d Linha: %d",10,0
section .text
    global main
    extern printf

main:
    mov eax, matriz ;primeiro elemento
    mov ebx, [matriz + 4]
    mov esi, 18
    call maior

    mov eax, 0
    ret
;Recebe uma metriz e retorna maior elemento em eax e edx e  com linha e coluna do maior numero
maior: 
    mov ecx, [eax]
    mov edx, [ebx]
    ;compa
    cmp ecx, edx
    jle cd ;if maior igual

    add ebx, 4
    dec esi
    jnz maior
    jmp fm

    cd:
        mov eax, ebx
        add ebx, 4
        dec esi
        jnz maior
        jmp fm
    fm:
        mov ebx, [eax]
    push ebx
    push P_MAIOR
    call printf
    add esp, 8
    
    ; === A LÓGICA PASSO A PASSO SEM ATALHOS ===
    mov ebx, matriz
    sub eax, ebx       ; EAX agora tem os Bytes (ex: 12)
    
    ; 1. Converte Bytes para Índice (Divide por 4)
    mov ecx, 4
    xor edx, edx
    div ecx            ; EAX = 12 / 4 = 3 (Índice 3)
    
    ; 2. Acha a Linha e Coluna (Divide o Índice por 3)
    mov ecx, 3         ; Divisor é 3 colunas
    xor edx, edx
    div ecx            ; EAX = 3 / 3 = 1. 
                       ; EAX guarda a LINHA (Quociente)
                       ; EDX guarda a COLUNA (Resto)

    ; 3. Imprime
    push edx           ; Coluna
    push eax           ; Linha
    push P_POSIÇÂO
    call printf
    add esp, 12
    
    ret
menor:
    mov ecx, [eax]
    mov edx, [ebx]
    ;compa
    cmp ecx, edx
    jge cd ;if maior igual

    add ebx, 4
    dec esi
    jnz maior
    jmp fm

    cd:
        mov eax, ebx
        add ebx, 4
        dec esi
        jnz maior
        jmp fm
    fm:
        mov ebx, [eax]
    push ebx
    push P_MAIOR
    call printf
    add esp, 8
    
    ; === A LÓGICA PASSO A PASSO SEM ATALHOS ===
    mov ebx, matriz
    sub eax, ebx       ; EAX agora tem os Bytes (ex: 12)
    
    ; 1. Converte Bytes para Índice (Divide por 4)
    mov ecx, 4
    xor edx, edx
    div ecx            ; EAX = 12 / 4 = 3 (Índice 3)
    
    ; 2. Acha a Linha e Coluna (Divide o Índice por 3)
    mov ecx, 3         ; Divisor é 3 colunas
    xor edx, edx
    div ecx            ; EAX = 3 / 3 = 1. 
                       ; EAX guarda a LINHA (Quociente)
                       ; EDX guarda a COLUNA (Resto)

    ; 3. Imprime
    push edx           ; Coluna
    push eax           ; Linha
    push P_POSIÇÂO
    call printf
    add esp, 12
    
    ret
