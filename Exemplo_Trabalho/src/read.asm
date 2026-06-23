%include "struct_asm.inc" 
;ebx = bl, bh, e bx
;eai = al, ah, e ax

section .text
global verificar_prefixo_asm
global comparar_strings_asm
global obter_livro_emprestado_asm

; Retorna: 1 (Deu Match!), 0 (Nao bateu)
; comparamos byte a byte cada letra
verificar_prefixo_asm:
    enter 0,0
    push esi
    push edi
    push ebx

    ; Pega os ponteiros passados pelo C
    mov esi, [ebp + 8]  ; (ex: "Herbert")
    mov edi, [ebp + 12] ; (ex: "He")

.loop_compara:
    mov bl, byte [edi]  ; Pega uma letra do que o usuario digitou
    
    ; Se chegamos no final da string do usuario (\0) e não deu erro até agora,
    ; significa que TUDO o que ele digitou bateu com o inicio do nome! (MATCH)
    cmp bl, 0
    je .match

    mov al, byte [esi]  ; Pega a letra do banco dde dados
    
    ; Se o nome do banco acabou antes do nome digitado, não bateu
    cmp al, 0
    je .nao_bateu

    ; Compara as duas letras
    cmp al, bl
    jne .nao_bateu ;if diferentes return 0

    inc esi
    inc edi
    jmp .loop_compara ;if iguais, avanca para a proxima letra de ambos

.match:
    mov eax, 1
    jmp .fim

.nao_bateu:
    mov eax, 0

.fim:
    pop ebx
    pop edi
    pop esi
    leave
    ret

comparar_strings_asm:
    push ebp
    mov ebp, esp
    push esi
    push edi

    mov esi, [ebp + 8]
    mov edi, [ebp + 12] 

.loop_compara:
    mov al, byte [esi]
    mov cl, byte [edi]

    cmp al, cl
    jne .diferentes

    cmp al, 0 
    je .iguais

    inc esi
    inc edi
    jmp .loop_compara
.iguais:
    mov eax, 1
    jmp .fim

.diferentes:
    mov eax, 0

.fim:
    pop edi
    pop esi
    pop ebp
    ret

; Livro* obter_livro_emprestado_asm(Aluno* aluno, int indice_gaveta);
; Retorna: O ponteiro para o Livro, ou 0 (NULL) se estiver vazio.
obter_livro_emprestado_asm:
    push ebp
    mov ebp, esp
    push ebx

    ; Puxa os parâmetros da pilha do C
    mov eax, [ebp + 8]   ; EAX = Ponteiro base do Aluno
    mov ecx, [ebp + 12]  ; ECX = Índice 'j' (0, 1, 2, 3 ou 4)

    mov ebx, [eax + OFF_PTR_EMP + ecx*4] ; EBX recebe o ponteiro para 'Emprestimo'

    cmp ebx, 0
    je .gaveta_vazia     ; Se for NULL (0), pula para o final

    ; --- A CORREÇÃO ESTÁ AQUI ---
    ; Pula os 4 bytes da variável 'ativo' para achar o ponteiro 'livro_alugado'
    mov eax, [ebx + 4]   
    jmp .fim

.gaveta_vazia:
    mov eax, 0

.fim:
    pop ebx
    pop ebp
    ret