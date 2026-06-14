section .data
    

section .text
    global soma_asm

soma_asm:
    push ebp
    mov ebp, esp

    mov eax, [ebp + 8]
    mov ecx, [ebp + 12]

    add eax, ecx

    mov esp, ebp
    pop ebp
    ret