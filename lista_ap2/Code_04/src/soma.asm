;registradores que não podem ser alteradas sem antes dar um push
;EBX ESI EDI

section .data
    

section .text
    global MAX_asm

MAX_asm:
    push ebp
    mov ebp, esp

    mov eax, [ebp + 8]
    mov ecx, [ebp + 12]

    cmp eax, ecx
    jl .menor

    jmp .fim

.menor:
    mov eax, ecx

.fim:
    mov esp, ebp
    pop ebp
    ret
