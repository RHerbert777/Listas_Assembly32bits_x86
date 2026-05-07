section .data
    Format_s DB "%d",0
    Format_p DB "A soma dos elementos é: %d", 10, 0
    Format_v DB "| %d |", 0
    Queb DB "", 10, 0
    Tam equ 10 ;Tamanho do array

section .bss
    Array resd 10
section .text
    global main
    extern printf
    extern scanf

main:
    mov esi, 10
    mov ebx, Array

    call loop_array

    mov eax, 0    ;acm
    mov esi, 10   ;conter
    mov ebx, Array  
    
    call loop_soma

    push eax 
    push Format_p 
    call printf 
    add esp, 8 

    mov esi, 10
    mov ebx, Array
    call imp_vet
    
    push Queb
    call printf
    add esp, 4

    mov eax, 0
    ret

loop_soma:

    add eax, [ebx] ;eax += ebx
    add ebx, 4
    
    ;parada
    dec esi
    jnz loop_soma

    ret
    
;recebe:
;   esi tamanho do array
;   ebx endereço do primeiro elemento do array
;retorna:
;   array com n posiçoes preenchido da memoria
loop_array: 
    
    ; Scanning the first number
    push ebx;
    push Format_s
    call scanf
    add esp, 8 ; limpar a pilha

    add ebx, 4

    dec esi
    jnz loop_array

    ret

imp_vet:
    mov eax, [ebx]
    push eax
    push Format_v
    call printf
    add esp, 8

    add ebx, 4

    dec esi
    jnz imp_vet

    ret
