;registradores que não podem ser alteradas sem antes dar um push
;EBX ESI EDI

section .data

section .text
    global min_max

min_max:
    push ebp
    mov  ebp, esp
    push ebx

    mov eax, [ebp + 8] ;a
    mov ebx, [ebp + 12];b
    mov ecx, [ebp + 16];c
    mov edx, [ebp + 20];min
    ;min
    cmp ecx, ebx ;se continou ecx menor
    jg  .min_caso2 ;ou ebx < eax ou eax < ebx

    cmp ecx, eax ;se continuou ecx menor
    jg .else_min2 ; caso se eax < eax

    mov [edx], ecx
    jmp .max
.min_caso2:
    cmp ebx, eax
    jg .else_min2

    mov [edx], ebx
    jmp .max 
.else_min2:
    mov [edx], eax  ;? Fiz somente a logica do min, o max so copiei e troquei de jg para jl
.max:
    mov edx, [ebp + 24] ; ponteiro max
    
    cmp ecx, ebx ;se continou ecx menor
    jl .max_caso2

    cmp ecx, eax ;se continuou ecx menor
    jl .else_max2

    mov [edx], ecx
    jmp .fim
.max_caso2:
    cmp ebx, eax
    jl .else_max2

    mov [edx], ebx
    jmp .fim
.else_max2:
    mov [edx], eax
.fim:
    pop ebx

    mov esp, ebp
    pop ebp
    ret