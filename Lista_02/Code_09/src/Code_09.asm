; M = [(N1 * 1) + (N2 * 2) + (N3 * 3)] / 3 
section .data
    format_s db "%d",0
    format_m db "Média: %d",10,0
section .bss
N1 resb 1
N2 resb 1
N3 resb 1

section .text
global main
extern scanf
extern printf

main:
    
    push N1
    push format_s
    call scanf
    add esp, 8

    push N2
    push format_s
    call scanf
    add esp, 8

    push N3
    push format_s
    call scanf
    add esp, 8

    call med
    
    push eax 
    push format_m
    call printf
    add esp, 8

    mov eax, 0
    ret

med:

    mov ecx, [N1]
    
    mov ebx, [N2]
    mov eax, 2
    mul ebx
    add ecx, eax


    mov ebx, [N3]
    mov eax, 3
    mul ebx
    add ecx, eax

    mov eax, ecx     
    mov ebx, 3 
    mov edx, 0   
    div ebx          

    ret
