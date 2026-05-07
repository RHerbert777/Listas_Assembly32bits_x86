section .data
format_p db "| %d |",10,0

section .bss
vet resb 100

section .text
global main
extern printf

main:
    mov edi, vet  ;Endereço do primeiro elemento
    mov esi, 1000 ;Repetição laço
    call lps
    
    mov edi, vet
    mov esi, 0
    call imp

    mov eax, 0 
    ret
lps:

    mov eax, esi
    mov edx, 0
    mov ebx, 11
    div ebx

    ;if edx resto zero
    cmp edx, 0
    jz pdd

    lop:
    ;logica loop
    inc esi
    cmp esi, 2000
    jne lps

    ret

pdd: ;add vetor

    mov [edi], esi
    add edi, 4
    jmp lop

imp:
    mov eax, [edi]
    push eax
    push format_p
    call printf
    add esp, 8
    add edi, 4

    inc esi
    cmp esi, 100
    jne imp

    ret
