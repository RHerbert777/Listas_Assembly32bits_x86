;=== ALUNO ===

TAM_NOME       equ 64
TAM_MATRICULA  equ 6

struc Aluno
    .id          resd 1              ; 4 bytes  (Offset 0)
    .nome        resb TAM_NOME       ; 64 bytes (Offset 4)
    .matricula   resb TAM_MATRICULA  ; 6 bytes  (Offset 68)
    
    .pad         resb 2              ; 2 bytes  (Offset 74) - ALINHAMENTO INTERNO
    
    .emprestimos resd 1              ; 4 bytes  (Offset 76 - Múltiplo de 4!)
    .ativo       resd 1              ; 4 bytes  (Offset 80 - Múltiplo de 4!)
endstruc
; Total cravado: 84 bytes