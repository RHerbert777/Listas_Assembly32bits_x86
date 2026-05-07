section .data
format_p db "%d",10,0
format_s db "%d",0
msg_in db "Interupção",0

section .bss
num resd 1
    
section .text
global main    
extern scanf
extern printf
main:
    push tratador
    push 2 ;ctrl + c
    call signal
    add esp, 8
    
    
    push num
    push format_s
    call scanf
    add esp, 8
    
    mov esi, [num]

ls:
    cmp esi, 0
    je fim
            
fim:
    mov eax, 0
    ret

tratador:
    push msg_in
    call printf
    add esp, 4
    
    push 0
    call exit       ; Finaliza o programa imediatamente

