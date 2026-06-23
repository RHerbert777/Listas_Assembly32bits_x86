%include "struct_asm.inc"

section .text
global atualiza_nome_asm
global atualiza_endereco_asm
global atualiza_telefone_asm

global atualiza_titulo_livro_asm
global atualiza_autor_livro_asm
global atualiza_quantidade_livro_asm

extern validar_char

atualiza_nome_asm:
    enter 0,0
    push esi
    push edi

    mov edi, [ebp + 8]       ; EDI = Ponteiro do aluno
    add edi, OFF_NOME    ; EDI = Aponta para o nome do aluno

    mov esi, [ebp + 12]      ; ESI = Ponteiro do buffer (novo nome)

    push esi                 ; Empilha o buffer como parâmetro para validar_char
    call validar_char
    add esp, 4               ; Limpa o parâmetro da pilha (Convenção C/cdecl)

    cmp eax, 1               ; A validação retornou 1 (Sucesso)?
    jne .ERRO                ; SE NÃO FOR IGUAL A 1, PULA PARA O ERRO!

.loop_copia:
    mov al, byte [esi]       
    mov byte [edi], al       

    cmp al, 0                
    je .fim_copia            

    inc esi                  
    inc edi                  
    jmp .loop_copia

.fim_copia:
    mov eax, 1               ; Prepara o retorno 1 (Sucesso na cópia)
    jmp .fim

.ERRO:
    mov eax, 0               ; Prepara o retorno 0 (Falha na validação)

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

    ; 1. PEGANDO OS PARÂMETROS E AJUSTANDO O OFFSET
    mov edi, [ebp + 8]       ; EDI = Ponteiro base do Aluno
    add edi, OFF_ENDR ; Pula exatamente para aluno->endereco

    mov esi, [ebp + 12]      ; ESI = Ponteiro do buffer (novo endereço)

    ; 2. LAÇO DE CÓPIA DIRETA
.loop_copia:
    mov al, byte [esi]       ; Pega 1 byte do buffer
    mov byte [edi], al       ; Joga na memória oficial da struct

    cmp al, 0                ; Copiou o \0 (fim da string)?
    je .fim_copia            ; Se sim, finaliza!

    inc esi                  ; Próxima letra da origem
    inc edi                  ; Próximo espaço do destino
    jmp .loop_copia

.fim_copia:
    mov eax, 1               ; Retorna 1 (Sucesso garantido, sem validação)
    
    pop edi
    pop esi
    pop ebp
    ret

; ==============================================================================
; int atualiza_telefone_asm(Aluno* aluno, char* novo_telefone)
; Retorna: 1 (Sucesso) | 0 (Falha: Letras misturadas ou tamanho != 12)
; ==============================================================================
atualiza_telefone_asm:
    push ebp
    mov  ebp, esp
    push ebx
    push esi
    push edi

    ; --------------------------------------------------------------------------
    ; PASSO 1: VALIDAÇÃO DE CONTEÚDO E TAMANHO
    ; --------------------------------------------------------------------------
    mov esi, [ebp + 12]      ; ESI = Ponteiro do buffer (telefone digitado)
    mov ecx, 0               ; ECX = Nosso contador de dígitos (tamanho)

.loop_valida:
    mov al, byte [esi]       ; Pega 1 byte do buffer
    
    cmp al, 0                ; Fim da string (\0)?
    je .verifica_tamanho     ; Se sim, vai conferir se deu 12 dígitos

    ; Verifica se está fora da faixa '0' a '9' (Tabela ASCII: 48 a 57)
    cmp al, '0'              ; Compara com o caractere '0'
    jl .ERRO                 ; Se for menor (ex: espaço, /, -), aborta!
    cmp al, '9'              ; Compara com o caractere '9'
    jg .ERRO                 ; Se for maior (ex: letras A-Z), aborta!

    inc ecx                  ; É um número válido! Conta +1 no tamanho
    inc esi                  ; Avança para o próximo caractere
    jmp .loop_valida

.verifica_tamanho:
    ; Chegamos no \0. O ECX tem a quantidade exata de números digitados.
    cmp ecx, 12
    jne .ERRO                ; Se for diferente de 12 (passou ou faltou), aborta!

    ; --------------------------------------------------------------------------
    ; PASSO 2: TRANSAÇÃO SEGURA PARA A STRUCT
    ; --------------------------------------------------------------------------
    ; Se não pulou para o ERRO, a string é perfeita!
    mov edi, [ebp + 8]       ; EDI = Ponteiro base do Aluno
    add edi, OFF_TELEFONE ; EDI = Pula para a gaveta do telefone

    mov esi, [ebp + 12]      ; Reseta o ESI para o início do buffer de novo

.loop_copia:
    mov al, byte [esi]       
    mov byte [edi], al       

    cmp al, 0                
    je .SUCESSO              ; Copiou o \0? Fim de jogo.

    inc esi                  
    inc edi                  
    jmp .loop_copia

    ; --------------------------------------------------------------------------
    ; RETORNOS
    ; --------------------------------------------------------------------------
.SUCESSO:
    mov eax, 1               ; Retorna 1
    jmp .FIM

.ERRO:
    mov eax, 0               ; Retorna 0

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

    ; 1. PREPARANDO OS PONTEIROS E O OFFSET
    mov edi, [ebp + 8]       ; EDI = Ponteiro base do Livro
    add edi, OFF_NOME_LVR    ; EDI = Pula exatamente para a variável livro->nome

    mov esi, [ebp + 12]      ; ESI = Ponteiro do buffer (novo título digitado)

    ; 2. LAÇO DE CÓPIA DIRETA (Substituição byte a byte)
.loop_copia:
    mov al, byte [esi]       ; Pega 1 letra do buffer (origem)
    mov byte [edi], al       ; Joga direto na memória oficial do struct (destino)

    cmp al, 0                ; Era o '\0' (fim do texto)?
    je .fim_copia            ; Se sim, terminou!

    inc esi                  ; Avança 1 byte no buffer
    inc edi                  ; Avança 1 byte na struct
    jmp .loop_copia

.fim_copia:
    mov eax, 1               ; Prepara o retorno 1 (Sucesso)
    
    pop edi
    pop esi
    pop ebp
    ret

global atualiza_autor_livro_asm

; ==============================================================================
; int atualiza_autor_livro_asm(Livro* livro, char* novo_autor)
; Retorna: 1 (Sucesso) | 0 (Falha: Contém números)
; ==============================================================================
atualiza_autor_livro_asm:
    push ebp
    mov  ebp, esp
    push ebx
    push esi
    push edi

    ; --------------------------------------------------------------------------
    ; PASSO 1: VALIDAÇÃO (Bloqueando números)
    ; --------------------------------------------------------------------------
    mov esi, [ebp + 12]      ; ESI = Ponteiro do buffer (novo autor)

.loop_valida:
    mov al, byte [esi]       ; Pega 1 letra
    
    cmp al, 0                ; Fim da string?
    je .validacao_ok         ; Se leu tudo sem bater no ERRO, passou no teste!

    ; Verifica se é um número (Tabela ASCII: '0' é 48, '9' é 57)
    cmp al, '0'
    jl .proxima_letra        ; Se for menor que '0' (ex: espaço, vírgula), tá liberado!
    
    cmp al, '9'
    jle .ERRO                ; Se for MAIOR ou IGUAL a '0' E MENOR ou IGUAL a '9', é número! Aborta!

.proxima_letra:
    inc esi
    jmp .loop_valida

    ; --------------------------------------------------------------------------
    ; PASSO 2: TRANSAÇÃO NA MEMÓRIA
    ; --------------------------------------------------------------------------
.validacao_ok:
    mov edi, [ebp + 8]       ; EDI = Ponteiro base do Livro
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

    ; --------------------------------------------------------------------------
    ; RETORNOS
    ; --------------------------------------------------------------------------
.SUCESSO:
    mov eax, 1               ; Devolve 1 para o C
    jmp .FIM

.ERRO:
    mov eax, 0               ; Devolve 0 para o C

.FIM:
    pop edi
    pop esi
    pop ebx
    pop ebp
    ret

atualiza_quantidade_livro_asm:
    push ebp
    mov  ebp, esp
    push edi

    ; 1. PREPARANDO O PONTEIRO E O OFFSET DO BANCO DE DADOS
    mov edi, [ebp + 8]          ; EDI = Ponteiro base do Livro
    add edi, OFF_QUANT ; EDI = Pula para a gaveta exata da 'quantidade'

    ; 2. RECUPERANDO O VALOR (Não é um ponteiro!)
    mov eax, [ebp + 12]         ; EAX recebe o número real (ex: 5, 20, 100)

    ; 3. ESCRITA DIRETA E INSTANTÂNEA NA MEMÓRIA
    mov dword [edi], eax        ; Substitui os 4 bytes na struct pelo valor de EAX

    ; 4. FINALIZAÇÃO
    mov eax, 1                  ; Retorna 1 para o C sinalizando o sucesso
    
    pop edi
    pop ebp
    ret