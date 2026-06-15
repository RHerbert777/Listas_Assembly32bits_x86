;!ALUNOS --------------------------------------------

; Tamanho da struct Aluno:
; int matricula  = 4 bytes  (offset 0)
; char nome[50]  = 50 bytes (offset 4)
; char endereço[50] = 50 bytes (offset 54)
; char email[50] = 50 bytes (offset 104)
; Total          = 154 bytes (offset 154)

%define ALUNO_SIZE   140
%define OFF_MATR     0
%define OFF_NOME     4
%define OFF_ENDR     54
%define OFF_TELEFONE 104
%define OFF_QTD_EMP  116
%define OFF_PTR_EMP  120

%define LIVRO_SIZE   118
%define OFF_ISBN 0   0
%define OFF_NOME_LVR 14
%define OFF_AUTOR    54
%define OFF_QUANT    104