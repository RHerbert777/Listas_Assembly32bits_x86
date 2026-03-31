section .data
    Format_S db "soma eh:%d ", 10, 0

section .text
    global main
    extern printf

main:
    mov eax, 2
    mov ebx, 3
    add eax, ebx

    push eax
    push Format_S
    call printf
    add esp, 8

    mov eax, 0
    ret