section .data
    fmt_str     db  "%s", 0
    msg_sucesso db  "cadastrado realizado - [asm]", 10, 0
    msg_ERRO    db  "Erro ao cadastrar aluno!", 10, 0

section .text
    extern printf
    
    ; Exportando os rótulos para outros arquivos usarem
    global erro_global
    global sucesso_global

; ----------------------------------------------------------------
; SAÍDA DE ERRO
; Contrato: A função original já deve ter empilhado a msg de erro!
; ----------------------------------------------------------------
erro_global:
    push fmt_str
    call printf
    add esp, 8
    
    mov eax, 0          ; Retorna 0 para o C
    jmp epilogo_comum

; ----------------------------------------------------------------
; SAÍDA DE SUCESSO
; ----------------------------------------------------------------
sucesso_global:
    push msg_sucesso
    push fmt_str
    call printf
    add esp, 8
    
    mov eax, 1          ; Retorna 1 para o C

; ----------------------------------------------------------------
; EPÍLOGO (A Limpeza da Pilha)
; Contrato: O chamador DEVE ter salvo EBX, EDI e ESI.
; ----------------------------------------------------------------
epilogo_comum:
    pop ebx 
    pop edi     
    pop esi
      
    mov esp, ebp
    pop ebp     
    ret                 ; Volta direto para a linguagem C!