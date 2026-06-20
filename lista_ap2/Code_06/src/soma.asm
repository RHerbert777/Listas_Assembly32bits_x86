;registradores que não podem ser alteradas sem antes dar um push
;EBX ESI EDI

section .data

section .text
    global conta_bit

conta_bit:

    push ebp
    mov ebp, esp

    mov ecx, [ebp + 8]
    xor eax, eax

.loop:
    cmp ecx, 0 ;se variavel zerou fez todos os deslocamentos
    je .fim

    shr ecx, 1 ;realiza o deslocamento
    adc eax, 0 ;se deslocado gerar flag de cary soma a flag em eax
    ;o zero do adc é obrigatorio ele faz eax = eax + 0 + flag


    jmp .loop

.fim:
    mov esp, ebp 
    pop ebp
    ret