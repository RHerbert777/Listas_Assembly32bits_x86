section .data
    format_S db "%d", 0
    format_P  db "Seu valor é par: %d",10,  0
    format_I  db "Seu valor é ímpar: %d",10,  0

section .bss
  num1 resd 1

section .text
    global main
    extern scanf
    extern printf
main:
    ;chamada scanf
    push num1
    push format_S
    call scanf
    add esp, 8

    ;movendo eax
    mov eax, [num1]
    
    ;eax AND 1 para verificar se o número é par ou ímpar
    test eax, 1
    jz par ; se zero falso logo é par

impar:
    push eax
    push format_I
    call printf
    add esp, 8

jmp fim
par:
    push eax
    push format_P
    call printf
    add esp, 8
jmp fim

fim:
    mov eax, 0
    ret