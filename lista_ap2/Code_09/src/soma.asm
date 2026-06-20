;registradores que não podem ser alteradas sem antes dar um push
;EBX ESI EDI

section .data

section .text
    global soma_array

    %define array 0
    %define Num 20
    %define total 24
soma_array:
    enter 0,0
    push ebx

    mov ebx, [ebp + 8] ;ebx tem ponteiro 
    mov ecx, [ebp + 12] ;variavel de contagem
    

    xor eax, eax ;eax = 0 
    xor edx, edx
.loop_soma:
    
    cmp edx, ecx
    je .fim
    
    add eax, [ebx + edx * 4]
    
    inc edx
    
    jmp .loop_soma
.fim:
    pop ebx
    leave
    ret