; Estruturas para o sistema de biblioteca -----------------------
struc Livro
    .id         resd 1          ; int 32 bits
    .titulo     resb 64
    .autor      resb 48
    .disponivel resb 1          ; 1 = disponível, 0 = emprestado
    .pad        resb 3          ; alinhamento
endstruc
;total: 4 + 64 + 48 + 1 + 3 = 120 bytes

; EMPRESTIMO ----------------------------------------------------
struc Emprestimo
    .id             resd 1      ; id do empréstimo
    .id_livro       resd 1      ; Aponta para o livro emprestado
    .matricula      resb 16     ; matrícula do aluno
    .timestamp_ret  resd 1      ; unix timestamp da retirada
    .timestamp_lim  resd 1      ; retirada + 7 dias em segundos
    .devolvido      resb 1      ; 0 = ativo, 1 = devolvido
    .pad            resb 3
endstruc
; total: 4+4+16+4+4+1+3 = 36 bytes

struc Sistema
    .dias_simulados      resd 1  
    .proximo_id_livro    resd 1  
    .proximo_id_emp      resd 1  
endstruc  