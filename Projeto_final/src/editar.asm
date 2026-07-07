%include "struct_asm.inc"

section .text
global atualiza_nome_asm
global atualiza_endereco_asm
global atualiza_telefone_asm

global atualiza_titulo_livro_asm
global atualiza_autor_livro_asm
global atualiza_quantidade_livro_asm

global buscar_aluno_por_matricula_asm

extern validar_char
extern total_alunos
extern banco_aluno
;========================================================
; * Descrição: Função de busca aluno por matricula
; * Entrada:   matricula do aluno.
; * Saida:     Ponteiro para aluno no banco
;========================================================
buscar_aluno_por_matricula_asm:
    push ebp
    mov  ebp, esp
    push ebx
    push ecx
    push edx

    mov edx, [ebp + 8]          ; matrícula buscada

    mov ecx, [total_alunos]
    cmp ecx, 0
    jz  .nao_encontrado ;if banco vazio

    mov ebx, banco_aluno

.loop_busca: 
    cmp dword [ebx + OFF_MATR], edx
    je  .encontrado ;* if matricula digitada = banco

    add ebx, ALUNO_SIZE
    dec ecx
    jnz .loop_busca
.nao_encontrado:
    xor eax, eax
    jmp .fim
.encontrado:
    mov eax, ebx
.fim:
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret

;recebemos o pontero do aluno
atualiza_nome_asm:
    enter 0,0
    push esi
    push edi

    mov edi, [ebp + 8] ;ptr alun
    add edi, OFF_NOME  ; edi ->nome

    mov esi, [ebp + 12]

    ;*if o que o usuario digitou é valido?
    push esi
    call validar_char
    add esp, 4

    cmp eax, 1
    jne .ERRO ;if falso 

.loop_copia:
    mov al, byte [esi]       
    mov byte [edi], al       

    cmp al, 0                
    je .fim_copia ;* chegamos ao final?     

    inc esi                  
    inc edi                  
    jmp .loop_copia

.fim_copia:
    mov eax, 1
    jmp .fim

.ERRO:
    mov eax, 0

.fim:
    pop edi
    pop esi
    leave
    ret

atualiza_endereco_asm:
    push ebp
    mov  ebp, esp
    push esi
    push edi

    mov edi, [ebp + 8]
    add edi, OFF_ENDR ; Pula exatamente para aluno->endereco

    mov esi, [ebp + 12] ; ptr buffer

.loop_copia:
    mov al, byte [esi]       
    mov byte [edi], al       

    cmp al, 0 ; Copiou o \0 (fim da string)?
    je .fim_copia

    inc esi                  
    inc edi                  
    jmp .loop_copia

.fim_copia:
    mov eax, 1
    
    pop edi
    pop esi
    pop ebp
    ret


atualiza_telefone_asm:
    push ebp
    mov  ebp, esp
    push ebx
    push esi
    push edi

    mov esi, [ebp + 12]
    mov ecx, 0

;*Verificamos os numeros
.loop_valida:
    mov al, byte [esi]
    
    cmp al, 0
    je .verifica_tamanho

    cmp al, '0'
    jl .ERRO
    cmp al, '9'
    jg .ERRO

    inc ecx
    inc esi
    jmp .loop_valida

.verifica_tamanho:
    cmp ecx, 12
    jne .ERRO ; Se for diferente de 12 

    ;*add novo numero
    mov edi, [ebp + 8]
    add edi, OFF_TELEFONE

    mov esi, [ebp + 12]

.loop_copia:
    mov al, byte [esi]       
    mov byte [edi], al       

    cmp al, 0                
    je .SUCESSO

    inc esi                  
    inc edi                  
    jmp .loop_copia


.SUCESSO:
    mov eax, 1
    jmp .FIM

.ERRO:
    mov eax, 0

.FIM:
    pop edi
    pop esi
    pop ebx
    pop ebp
    ret

atualiza_titulo_livro_asm:
    push ebp
    mov  ebp, esp
    push esi
    push edi

    mov edi, [ebp + 8]
    add edi, OFF_NOME_LVR

    mov esi, [ebp + 12]

.loop_copia:
    mov al, byte [esi]
    mov byte [edi], al

    cmp al, 0
    je .fim_copia

    inc esi
    inc edi
    jmp .loop_copia

.fim_copia:
    mov eax, 1
    
    pop edi
    pop esi
    pop ebp
    ret

atualiza_autor_livro_asm:
    enter 0,0
    push ebx
    push esi
    push edi

    mov esi, [ebp + 12]

.loop_valida:
    mov al, byte [esi]
    
    cmp al, 0
    je .validacao_ok 

    cmp al, '0'
    jl .proxima_letra
    
    cmp al, '9'
    jle .ERRO

.proxima_letra:
    inc esi
    jmp .loop_valida

.validacao_ok:
    mov edi, [ebp + 8]   ; EDI = Ponteiro base do Livro
    add edi, OFF_AUTOR   ; Pula para a gaveta do autor

    mov esi, [ebp + 12]      ; Reseta o ESI para o começo do buffer

.loop_copia:
    mov al, byte [esi]
    mov byte [edi], al

    cmp al, 0
    je .SUCESSO

    inc esi
    inc edi
    jmp .loop_copia

.SUCESSO:
    mov eax, 1
    jmp .FIM

.ERRO:
    mov eax, 0

.FIM:
    pop edi
    pop esi
    pop ebx
    leave
    ret

atualiza_quantidade_livro_asm:
    push ebp
    mov  ebp, esp
    push edi

    mov edi, [ebp + 8]
    add edi, OFF_QUANT

    mov eax, [ebp + 12] 

    mov dword [edi], eax

    mov eax, 1
    
    pop edi
    pop ebp
    ret