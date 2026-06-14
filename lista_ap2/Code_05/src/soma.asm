;registradores que não podem ser alteradas sem antes dar um push
;EBX ESI EDI

section .data
    

section .text
    global abs_val

abs_val:
    push ebp
    mov ebp, esp
    push ebx

    mov eax, [ebp + 8]

    cmp eax, 0
    jl .menor

.menor:
    mov ebx, -1

    
