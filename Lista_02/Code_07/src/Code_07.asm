section .data
    Format_s DB "%d",0
    Format_p DB "A multiplicação dos elementos é: %d", 10, 0
    
section .bss
    Array resd 5
section .text
    global main
    extern printf
    extern scanf

main:
    
    mov esi, 5
    mov ebx, Array

    call loop_array

    mov eax, 1    ;acm (inicializado com 1 para multiplicação)
    mov esi, 5   ;conter (tamanho do array)
    mov ebx, Array  
    
    call loop_mult

    call fim

loop_mult:
    imul eax, [ebx]
    add ebx, 4
    
    
    ;parada
    dec esi
    jnz loop_mult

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

fim:

    push eax 
    push Format_p 
    call printf 
    add esp, 8 ;Limpa a pilha utilizada, 2 valores de 4 bytes 2x4=8

    mov eax, 1 ;sys_exit
    xor ebx, ebx ;status 0
    int 0x80 ;sys_exit
