; Codigo que implementa a = b + c + 100 onde, b e c seram definidos pelo usuario.
section .data
    format_S db "%d %d", 0
    format_P db "O resultado é: %d", 10, 0

section .bss
    ;reservando
    b resd 1
    c resd 1
section .text
    global main
    extern scanf
    extern printf
main:
    mov eax, 0 ; Limpando o registrador eax para uso futuro

    ;Lendo o valor 
    push b
    push c
    push format_S
    call scanf
    add esp, 12 ; Limpando a pilha após a chamada de scanf (3 argumentos * 4 bytes cada)
    
    ;algoritimo para calcular a = b + c + 100
    mov eax, 100
    add eax, [b]
    add eax, [c]

    ;Empilhando os argumentos para printf
    push eax
    push format_P
    call printf
    add esp, 8 ; Limpando a pilha após a chamada de printf 
    
;exit
mov eax, 0      
ret        ; Código de erro 0 (Tudo ocorreu bem)
    
