global bubble_sort

section .text

bubble_sort:
    push ebp
    mov ebp, esp
    push ebx
    push esi
    push edi

    mov esi, [ebp + 8]
    mov ebx, [ebp + 12]

    dec ebx
    cmp ebx, 0
    jle .fim

.loop_externo:
    mov ecx, 0

.loop_interno:
    cmp ecx, ebx
    jge .fim_interno

    mov eax, [esi + ecx*4]
    cmp eax, [esi + ecx*4 + 4]
    jle .proximo_elemento

    xchg eax, [esi + ecx*4 + 4]
    mov [esi + ecx*4], eax

.proximo_elemento:
    inc ecx
    jmp .loop_interno

.fim_interno:
    dec ebx
    jnz .loop_externo

.fim:
    pop edi
    pop esi
    pop ebx
    pop ebp
    ret