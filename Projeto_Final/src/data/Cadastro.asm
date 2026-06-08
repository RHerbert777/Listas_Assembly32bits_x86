section .text
    global cadastrar_aluno
    global cadastrar_livro

    extern banco_alunos
    extern banco_livros

; -------------------------------------------------------
; int cadastrar_aluno(Aluno *temp)
; Retorna 1 se sucesso, 0 se o banco estiver cheio.
; -------------------------------------------------------
cadastrar_aluno:
    push ebp
    mov  ebp, esp
    push ebx
    push esi
    push edi

    mov esi, [ebp + 8]        ; ESI = Ponteiro da struct temporária do C
    mov ecx, 0                ; Contador de 0 a 99
    mov ebx, banco_alunos     ; Endereço base

.procurar_aluno:
    cmp ecx, 100
    je .cheio_aluno           ;if não encontrou o aluno

    mov eax, 156              ; NOVO: Tamanho da struct Aluno (156 bytes)
    mul ecx
    mov edi, ebx
    add edi, eax              ; EDI = Endereço da gaveta atual

    cmp byte [edi + 72], 0    ; NOVO: Byte 72 é o bool 'Ativo'. 0 = Gaveta vazia!
    je .copiar_aluno

    inc ecx
    jmp .procurar_aluno

.copiar_aluno:
    push ecx                  ; Salva o índice
    mov ecx, 39               ; NOVO: 39 blocos de 4 bytes = 156 bytes
    rep movsd                 ; CÓPIA DE MEMÓRIA EM ALTA VELOCIDADE!
    pop ecx

    ; Força o byte 72 a ser 1 (Ativo) por segurança
    mov eax, 156
    mul ecx
    mov edi, ebx
    add edi, eax
    mov byte [edi + 72], 1

    mov eax, 1                ; Retorna Sucesso (1)
    jmp .fim_aluno

.cheio_aluno:
    mov eax, 0                ; Retorna Erro (0)

.fim_aluno:
    pop edi
    pop esi
    pop ebx
    mov esp, ebp
    pop ebp
    ret

; -------------------------------------------------------
; int cadastrar_livro(Livros *temp)
; -------------------------------------------------------
cadastrar_livro:
    push ebp
    mov ebp, esp
    push ebx
    push esi
    push edi

    mov esi, [ebp + 8]        ; ESI = Ponteiro do Livro do C
    mov ecx, 0
    mov ebx, banco_livros

.procurar_livro:
    cmp ecx, 100
    je .cheio_livro

    mov eax, 124              ; NOVO: Tamanho da struct Livros (124 bytes)
    mul ecx
    mov edi, ebx
    add edi, eax

    cmp byte [edi + 120], 0   ; NOVO: Byte 120 é o bool 'Livro_Status'
    je .copiar_livro

    inc ecx
    jmp .procurar_livro

.copiar_livro:
    push ecx
    mov ecx, 31               ; NOVO: 31 blocos de 4 bytes = 124 bytes
    rep movsd                 
    pop ecx

    ; Força o status a ser ativo
    mov eax, 124
    mul ecx
    mov edi, ebx
    add edi, eax
    mov byte [edi + 120], 1   ; NOVO: Livro_Status = true

    mov eax, 1                
    jmp .fim_livro

.cheio_livro:
    mov eax, 0                

.fim_livro:
    pop edi
    pop esi
    pop ebx
    mov esp, ebp
    pop ebp
    ret