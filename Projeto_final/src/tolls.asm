%include "struct_asm.inc"

section .text
    global validar_char
    global verificar_tamanho_texto

; int validar_char(char* texto);
; Retorna 1 se ok, 0 se contiver caracteres inválidos
validar_char:
    enter 0,0
    push edi             ; Salva o EDI antigo por segurança

    mov edi, [ebp + 8]   ; EDI agora guarda o endereço da string (char*)

.loop_letras:
    mov al, byte [edi]   ; Puxamos 1 byte (uma letra) da memória

    cmp al, 0 
    je .char_ok          ; Achou o '\0'? Então a palavra toda está OK!

    ; É espaço?
    cmp al, ' '
    je .proxima_letra

    ; É menor que 'A' (65)? 
    cmp al, 'A'                 
    jl .char_invalido

    cmp al, 'Z'
    jle .proxima_letra

    ; É menor que 'a' (97)?
    cmp al, 'a'
    jl .char_invalido

    cmp al, 'z'
    jle .proxima_letra

    jmp .char_invalido   ; Maior que 'z' (ex: { | } ~)

.proxima_letra:
    inc edi              ; Avança 1 byte na memória
    jmp .loop_letras

.char_ok:
    mov eax, 1           ; Retorna Sucesso
    jmp .fim_validar

.char_invalido:
    mov eax, 0

.fim_validar:
    pop edi
    leave
    ret

; Retorna: 1 (Tamanho OK) | 0 (Vazio ou maior/igual ao limite 50)
verificar_tamanho_texto:
    enter 0,0
    push esi

    mov esi, [ebp + 8]
    mov ecx, 0

.loop_conta:
    mov al, byte [esi]
    cmp al, 0            ; Achou o '\0'?
    je .analisa_tamanho

    inc ecx              ; Conta a letra
    inc esi              ; Avança o ponteiro
    jmp .loop_conta

.analisa_tamanho:
    cmp ecx, 0           ; O usuário apertou só ENTER (0 letras)?
    je .tamanho_erro

    cmp ecx, 50          ; [A CONSTANTE QUE VOCÊ COLOCOU]
    jge .tamanho_erro    ; [SUSPEITO 2] Se o tamanho for >= 50, ERRO!

.tamanho_ok:
    mov eax, 1           ; Sucesso!
    jmp .fim

.tamanho_erro:
    mov eax, 0           ; Erro!

.fim:
    pop esi
    leave
    ret