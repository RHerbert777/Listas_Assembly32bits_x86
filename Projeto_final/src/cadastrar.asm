%include "struct_asm.inc" 

section .text
    extern printf
    extern banco_aluno ;exportando as variaveis do c    
    extern total_alunos
    extern banco_livro
    extern total_livros
    
    extern validar_char

    ;função de busca de livro apartir de string no banco
    extern buscar_livro_por_isbn_asm
    extern verificar_tamanho_texto

    global Verifica_matricula_asm
    global Verifica_nome_alu_asm
    global Verifica_endereco_alu_asm
    global Verifica_telefone_asm
    global Verifica_ISBN_asm
    global Busca_ISBN_asm
    global Incrementar_estoque_asm
    global Verifica_nome_autor_asm
    global Verifica_nome_livro_asm
    global empres_verif_liv_asm
    global Verifica_data_asm



; recebe a matricula e verifica se compativel ou se existe alguem com ela
; Retorna: 1 (OK), 0 (Inválida), -1 (Já Existe)
Verifica_matricula_asm:
    enter 0,0
    push esi
    push edi
    push ebx

    mov eax, [ebp + 8] 

    ;*if matricula compativel 
    cmp eax, 100000 ;Se for letra (0) ou número pequeno, morre aqui.
    jl .matricula_invalida
    cmp eax, 999999 ;Se for muito grande morre aqui
    jg .matricula_invalida
    
    ;*if matricula ja existe 
    mov ecx, [total_alunos] 
    cmp ecx, 0
    je .matricula_livre ;*Banco vazio, return matricula não existe

    mov ebx, banco_aluno ;endereço base
.loop_busca:
    cmp dword [ebx + OFF_ALU_ATIVO], 1  ; Lê a flag no byte 0
    jne .proxima ;if = 0 aluno desativado

    mov edx, [ebx + OFF_MATR] ;comparamos matricula
    cmp eax, edx
    je .aluno_existe ;se existe aluno continua

.proxima:
    add ebx, ALUNO_SIZE
    dec ecx
    jnz .loop_busca
    
    jmp .matricula_livre
.aluno_existe:
    mov eax, -1
    jmp .fim

.matricula_invalida:
    mov eax, 0
    jmp .fim

.matricula_livre: ;se matricula não existe continue
    mov eax, 1

.fim:
    pop ebx
    pop edi
    pop esi

    leave
    ret

;Verifica se nome é valido, se não posuir nada alem de letras e espaços
;Retornos 1 (Nome ok) / 0 (Nome invalido)
Verifica_nome_alu_asm:
    enter 0,0
    
    mov eax, [ebp + 8]              ; Carrega o ponteiro do texto no EAX
    push eax                        ; Empilha o ponteiro
    call verificar_tamanho_texto    ; Chama a sua função (que já tem o 50 fixo)
    add esp, 4                      ; Limpa a pilha

    cmp eax, 1                      ; O tamanho foi aprovado?
    jne .reprovado                  ; Se falhou (EAX == 0), pula para o final

    mov eax, [ebp + 8]              
    push eax                        
    call validar_char               ; Verifica se só tem letras e espaços
    add esp, 4                      

    ; A validar_char já deixa 1 (OK) ou 0 (Erro) no EAX. 
    ; Então o trabalho está feito!
    jmp .fim

.reprovado:
    mov eax, 0                      ; Garante que retorna 0 para o C

.fim:
    leave
    ret

Verifica_endereco_alu_asm:
    enter 0,0
    
    mov eax, [ebp + 8]              ; Carrega o ponteiro do texto no EAX
    push eax                        ; Empilha o ponteiro
    call verificar_tamanho_texto    ; Chama a sua função (que já tem o 50 fixo)
    add esp, 4                      ; Limpa a pilha

    leave
    ret
; Verifica se telefone é valido, se não posuir nada alem de numeros e tiver
; exatamente 11 digitos ex: 88998914626 
; Retornos 1 (numero ok) / 0 (Numero invalido)
Verifica_telefone_asm:
    enter 0,0
    push esi

    mov esi, [ebp + 8]
    mov ecx, 0 ;contador
.loop_valida_telefone:
    mov al, byte [esi]

    cmp al, 0
    je .verifica_tamanho

    cmp al, '0'
    jl .telefone_invalido

    cmp al, '9'
    jg .telefone_invalido
    
    inc ecx
    inc esi
    jmp .loop_valida_telefone
.verifica_tamanho:
    cmp ecx, 11
    je .telefone_ok

.telefone_invalido:
    mov eax, 0
    jmp .fim

.telefone_ok:
    mov eax, 1

.fim:
    pop esi
    leave
    ret

;! =====================================================
;? LIVROS
;! =====================================================

; Verifica se codigo ISBN é valido, se existir somente numeros e tiver
; exatamente 13 digitos
; Retornos 1 (numero ok) / 0 (Numero invalido)
Verifica_ISBN_asm:
    enter 0,0
    push esi

    mov esi, [ebp + 8]
    mov ecx, 0 ;Contador
 .loop_valida_isbn:
    mov al, byte [esi]

    cmp al, 0
    je .verifica_tamanho

    cmp al, '0'
    jl .ISBN_invalido

    cmp al, '9'
    jg .ISBN_invalido
    
    inc ecx
    inc esi
    jmp .loop_valida_isbn

 .verifica_tamanho:
    cmp ecx, 13
    je .ISBN_OK
    jmp .ISBN_invalido

 .ISBN_OK:
    mov eax, 1
    jmp .fim
 .ISBN_invalido:
    mov eax, 0

 .fim:
    pop esi
    leave
    ret
;Verifica se livro ja existe pelo isbn
;Retornos 0 (livro não encontrado) / x (Endereço do livro)
Busca_ISBN_asm:
    enter 0,0
    
    mov eax, [ebp + 8]

    push eax
    call buscar_livro_por_isbn_asm
    add esp, 4

    leave
    ret
;incrementa no estoque o com o parametro de ponteiro que o C passar
Incrementar_estoque_asm:
    enter 0,0

    ; Pega os parâmetros enviados pelo C
    mov eax, [ebp + 8]
    mov ecx, [ebp + 12]

    add dword [eax + OFF_QUANT], ecx

    leave
    ret

Verifica_nome_autor_asm:
    enter 0,0
    
    mov eax, [ebp + 8]   ; Carrega o ponteiro CORRETAMENTE no EAX
    push eax
    call verificar_tamanho_texto
    add esp, 4

    cmp eax, 1
    jne .reprovado

    mov eax, [ebp + 8]
    push eax             ; Empilha o ponteiro verdadeiro
    call validar_char 
    add esp, 4
    
    jmp .fim
 .reprovado:
    mov eax, 0                      ; Retorna 0 para o C

 .fim:
    leave
    ret

Verifica_nome_livro_asm:
    enter 0,0
    
    mov eax, [ebp + 8]   ; Carrega o ponteiro CORRETAMENTE no EAX
    push eax
    call verificar_tamanho_texto
    add esp, 4

    leave
    ret

;! =====================================================
;? EMPRESTIMOS
;! =====================================================
empres_verif_liv_asm:
    enter 0,0
    push esi
    
    mov esi, [ebp + 8]

    push esi
    call buscar_livro_por_isbn_asm
    add esp,8
    ;if eax = 0 não encontrado
    ;if encontrado retornamos pois eax tem o ponteiro para o livro

    pop esi
    leave
    ret

; int Verifica_data_asm(char* data);
; Retorna 1 (Formato perfeito e Data válida) | 0 (Erro)
Verifica_data_asm:
    enter 0,0
    push esi
    push ecx
    push edx

    mov esi, [ebp + 8]   
    mov ecx, 0           


.loop_data:
    mov al, byte [esi + ecx]

    cmp al, 0            
    je .analisa_tamanho

    cmp ecx, 2           
    je .valida_barra
    cmp ecx, 5           
    je .valida_barra

    cmp al, '0'
    jl .erro             
    cmp al, '9'
    jg .erro             
    jmp .avanca

.valida_barra:
    cmp al, '/'
    jne .erro            

.avanca:
    inc ecx
    cmp ecx, 11          
    je .erro             
    jmp .loop_data

.analisa_tamanho:
    cmp ecx, 10
    jne .erro

    movzx eax, byte [esi + 0]
    sub eax, '0'
    imul eax, 10
    
    movzx edx, byte [esi + 1]
    sub edx, '0'
    add eax, edx

    cmp eax, 1
    jl .erro
    cmp eax, 31
    jg .erro

    movzx eax, byte [esi + 3]
    sub eax, '0'
    imul eax, 10
    
    movzx edx, byte [esi + 4]
    sub edx, '0'
    add eax, edx

    cmp eax, 1
    jl .erro
    cmp eax, 12
    jg .erro

.sucesso:
    mov eax, 1
    jmp .fim

.erro:
    mov eax, 0

.fim:
    pop edx
    pop ecx
    pop esi
    leave
    ret