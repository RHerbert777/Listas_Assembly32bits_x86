%include "struct_asm.inc" 
section .data
  

section .text
    extern printf
    global verifica_pendencia_livro_asm
    global verifica_pendencia_aluno_asm

    extern total_emprestimos_gerais
    extern banco_emprestimo

; Buscamos no banco emprestimos se existe algum emprestimo atrelado ao livro  
; Retorna: 1 (Bloqueado/Pendência), 0 (Livre para excluir)
verifica_pendencia_livro_asm:
    enter 0,0
    push ebx
    push ecx
    push edx

    mov edx, [ebp + 8] ;pegamos o ponteiro

    mov ecx, [total_emprestimos_gerais]
    cmp ecx, 0
    je .livre ;if banco vazio, não posui pendencia

    mov ebx, banco_emprestimo ; EBX aponta para a primeira ficha

.loop_busca_pendencia:
    ;banco_emprestimo[i].ativo == 1 ?
    cmp dword [ebx + OFF_EMP_ATIVO], 1
    jne .proximo_vagao

    cmp dword [ebx + OFF_EMP_LIVRO_PTR], edx
    je .bloqueado
.proximo_vagao:
    add ebx, EMPRESTIMO_SIZE ; Avança exatos 32 bytes para a próxima ficha
    dec ecx
    jnz .loop_busca_pendencia

.livre:
    mov eax, 0
    jmp .fim

.bloqueado:
    mov eax, 1

.fim:
    pop edx
    pop ecx
    pop ebx
    leave
    ret
;verificamos a quantidade de emprestimos que o aluno possui
verifica_pendencia_aluno_asm:
    enter 0,0
    push ebx

    mov ebx, [ebp + 8];ptr aluno

    ;verificamos quantidade de emprestimos
    mov eax, [ebx + OFF_QTD_EMP]
    cmp eax, 0
    jg .bloqueado ;if != 0 posui pendencias

    ;desativamos cadastro
    mov dword [ebx + OFF_ALU_ATIVO], 0

    mov eax, 0; Retorna 0 (Tudo certo, aluno deletado)
    jmp .fim

.bloqueado:
    mov eax, 1 ; Retorna 1 (Pare! Ele ainda tem livros)

.fim:
    pop ebx
    leave
    ret