%include "struct_asm.inc" 
;ebx = bl, bh, e bx
;eai = al, ah, e ax

section .text
extern total_livros
extern banco_livro

global verificar_prefixo_asm
global comparar_strings_asm
global obter_livro_emprestado_asm
global buscar_livro_por_isbn_asm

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
    
    cmp bl, 0
    je .match ;*if chegamos ao final?

    mov al, byte [esi]  ; Pega a letra do banco
    
    cmp al, 0
    je .nao_bateu ;digitou muito?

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
    jne .diferentes ;if diferente?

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

obter_livro_emprestado_asm:
    push ebp
    mov ebp, esp
    push ebx

    mov eax, [ebp + 8]   ; EAX = Ponteiro base do Aluno
    mov ecx, [ebp + 12]  ; ECX = Índice 'j' (0, 1, 2, 3 ou 4)

    mov ebx, [eax + OFF_PTR_EMP + ecx*4] ; EBX recebe o ponteiro para 'Emprestimo'

    cmp ebx, 0
    je .gaveta_vazia ;if gaveta vazia

    mov eax, [ebx + 4]  
    jmp .fim

.gaveta_vazia:
    mov eax, 0

.fim:
    pop ebx
    pop ebp
    ret

; ideia base, implementamos a busca de string da biblioteca do c
; recebe o livro temporario que queremos verificar em ESI
; retorna o ponteiro para o livro encontrado ou 0 se não existe esse livro
buscar_livro_por_isbn_asm:
    enter 0,0
    push ebx
    push ecx
    push edx
    push esi
    
    mov esi, [ebp + 8] ;ponteiro base

    mov edx, [total_livros]
    cmp edx, 0
    je .nao_encontrado ;se banco vazio não encontrado

    mov ebx, banco_livro

.loop_varredura_banco:
    cmp dword [ebx + OFF_LVR_ATIVO], 1
    jne .proximo_livro ;if livro não ativo
    
    mov ecx, 0

.loop_compara_letras:
    mov al, byte [esi + ecx] ;temp
    mov ah, byte [ebx + ecx + OFF_ISBN] ;ptr base

    cmp al, ah
    jne .proximo_livro
    
    inc ecx
    cmp ecx, 13
    jne .loop_compara_letras ;if não é 13 letras

    mov eax, ebx
    jmp .fim_busca ;livro achado

.proximo_livro:
    add ebx, LIVRO_SIZE
    dec edx
    jnz .loop_varredura_banco
.nao_encontrado:
    mov eax, 0
.fim_busca:
    pop esi
    pop edx 
    pop ecx
    pop ebx
    leave
    ret