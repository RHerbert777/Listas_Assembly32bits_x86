;registradores que não podem ser alteradas sem antes dar um push
;EBX ESI EDI

section .data

section .text
    global troca_asm

troca_asm:
    push ebp
    mov ebp, esp
    push ebx

    mov eax, [ebp + 8]  ; ponteiro de a
    mov ebx, [ebp + 12] ; ponteiro de b

    mov ecx, [eax] ;valor de a
    mov edx, [ebx] ;valor de b

    mov [eax], edx ;troca os valores e coloca onde aponta o ponteiro
    mov [ebx], ecx


    pop ebx
    mov esp, ebp
    pop ebp
    ret