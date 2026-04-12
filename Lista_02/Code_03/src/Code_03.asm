section .data
    format_F db "Fist: %d",10,0
    format_L db "Last: %d",10,0
    format_s db "%d",0

section .bss
    Array resd 10 ;reservado 10 numeros inteiros 10x 4 bytes = 40 bytes
section .text
    global main
    extern printf
    extern scanf

main:
    mov esi, 10 ; contador para o loop
    mov ebx, Array ; ponteiro para o início do array
    
    call loop_array

    mov esi, 4
    mov eax, Array     ; ponteiro para o início do array
    mov ebx, Array + 4 ; pegando o segundo elemento do array

    call maior  

    ;print maior --------- 
    mov eax, [eax]
    push eax
    push format_F
    call printf
    add esp, 8 ; limpar a pilha

    ;call menor

    mov esi,4
    mov eax, Array
    mov ebx, Array + 4

    call menor

    ;print menor
    mov eax, [eax]
    push eax
    push format_L
    call printf
    add esp, 8

    ;fim
    mov eax, 0 
    ret

maior:    
    cmp esi, 40
    jz return_maior

    ;cmp eax, ebx
    mov ecx, [eax]
    cmp ecx, [ebx]
    jl cd_maior ;if eax < ebx
    
    ;else
    add esi, 4 ; não atualiza eax
    add ebx, 4
    jmp maior

    cd_maior: ;if eax < ebx / atualiza eax
        mov eax, ebx
        add esi, 4
        add ebx, 4 
        jmp maior

    
    return_maior:
    ret
menor:
    cmp esi, 40
    jz return_menor

    ;cmp eax, ebx
    mov ecx, [eax]
    cmp ecx, [ebx]
    jg cd_menor ;if eax < ebx
    
    ;else
    add esi, 4 ; não atualiza eax
    add ebx, 4
    jmp menor

    cd_menor: ;if eax < ebx / atualiza eax
        mov eax, ebx
        add esi, 4
        add ebx, 4 
        jmp menor
    return_menor:
    ret

loop_array: ;recebe endereço do array - retorna preenchido array[10]
    
    ; Scanning the first number
    push ebx;
    push format_s 
    call scanf
    add esp, 8 ; limpar a pilha

    add ebx, 4

    dec esi
    jnz loop_array

    ret