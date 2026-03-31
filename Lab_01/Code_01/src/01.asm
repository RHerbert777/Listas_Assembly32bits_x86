section .data
    format DB "Valor 1: %d Valor 2: %d",10, 0
section .text
    global main
    extern printf

main:
    mov eax, 5
    mov ebx, 2
    
    add ebx, eax
    push eax
    push ebx
    push format
    call printf
    add esp, 12
    
mov eax,0
ret
        
    