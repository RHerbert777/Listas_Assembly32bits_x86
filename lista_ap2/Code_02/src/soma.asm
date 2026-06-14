section .data
    

section .text
    global dobro_asm

dobro_asm:
    push ebp
    mov ebp, esp

    mov eax, [ebp + 8]
    mov ecx, eax
    add eax, ecx

    mov ebp, esp
    pop ebp
    ret