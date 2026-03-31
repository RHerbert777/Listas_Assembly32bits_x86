section .data
  ; Variáveis com valores iniciais
    Format_S db "%d",0
    Format_R db "O valor de x é: %d",10 ,0

section .bss
    Num1 resd 1

section .text
    global main
    extern scanf
    extern printf

main:
    mov eax, 0
    mov ebx, 0

    ;obtendo x
    push Num1
    push Format_S
    call scanf
    add esp, 8

    ;Logica Soma = B + 5
    mov eax, 5
    mov ebx, [Num1]
    add eax, ebx

    ;print
    push eax
    push Format_R
    call printf
    add esp, 8

    ; Retorna 0 no acumulador para finalizar
mov eax, 0
ret