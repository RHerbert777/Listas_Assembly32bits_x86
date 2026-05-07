section .data
    msg_input db "Digite a media do final aluno: ", 10, 0
    fmt_in db "%d", 0
    msg_invalid db "Voce digitou numero invalido ", 0
    msg_aprovado db "APROVADO!", 10, 0
    msg_reprovado db "REPROVADO!", 10, 0
    msg_fim db "Fim do programa! ", 10, 0

section .bss
    media resd 1

section .text
    global main
    extern printf
    extern scanf

main:
    mov dword [media], 0

loop_start:
    mov eax, [media]
    cmp eax, -1
    je loop_end

    push msg_input
    call printf
    add esp, 4

    push media
    push fmt_in
    call scanf
    add esp, 8

    mov eax, [media]

    cmp eax, -1
    jl invalido
    
    cmp eax, 10
    jg invalido

    cmp eax, 7
    jge aprovado

reprovado:
    push msg_reprovado
    call printf
    add esp, 4
    jmp loop_start

aprovado:
    push msg_aprovado
    call printf
    add esp, 4
    jmp loop_start

invalido:
    push msg_invalid
    call printf
    add esp, 4
    jmp loop_start

loop_end:
    push msg_fim
    call printf
    add esp, 4

    mov eax, 0
    ret