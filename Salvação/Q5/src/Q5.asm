section .data
    Format_s db "%d",0
    format_par db "A soma dos pares eh: %d", 10, 0
    format_impar db "A soma dos impares eh: %d", 10, 0
    par dd 0
    impar dd 0

section .bss
    array resd 10

section .text
global main
extern scanf, printf

main:
    mov ebx, array
    mov esi, 10
    call loop_array

    mov ebx, array
    mov esi, 10
    call soma_par

    mov ebx, array
    mov esi, 10
    call soma_impar

    call imprime_somas

    mov eax, 0 
    ret

loop_array: 
    push ebx
    push Format_s
    call scanf
    add esp, 8 
    add ebx, 4
    dec esi
    jnz loop_array
    ret

soma_par:
    mov eax, [ebx]
    test eax, 1
    jz eh_par

    add ebx, 4
    dec esi 
    jnz soma_par
    ret

eh_par:
    add [par], eax
    add ebx, 4
    dec esi
    jnz soma_par
    ret

soma_impar:
    mov eax, [ebx]
    test eax, 1
    jnz eh_impar

    add ebx, 4
    dec esi 
    jnz soma_impar
    ret

eh_impar:
    add [impar], eax
    add ebx, 4
    dec esi
    jnz soma_impar
    ret

imprime_somas:
   
    push dword [par]
    push format_par
    call printf
    add esp, 8

    push dword [impar]
    push format_impar
    call printf
    add esp, 8

    ret