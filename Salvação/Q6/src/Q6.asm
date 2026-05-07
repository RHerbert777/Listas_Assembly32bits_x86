section .data
format_s db "%d",0
format_p db " O numero eh: %d",10,0
val1 dd 10
val2 dd 20

section .bss

section .text
global main
extern printf
extern scanf

main:
    mov eax, [val1]
    push eax
    mov eax, [val2]
    push eax
    call proce

    add esp, 8

    push eax
    push format_p
    call printf
    add esp, 8

    mov eax, 0 
    ret
proce:
    mov eax, [esp + 4]
    add eax, [esp + 8]
    
    ret
