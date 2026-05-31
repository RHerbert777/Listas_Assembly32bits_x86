; === REGRAS DE NEGÓCIO ===
PRAZO_DIAS          equ 7           ; Prazo de empréstimo em dias
SEGUNDOS_DIA        equ 86400       ; 60 * 60 * 24
MULTA_DIA           equ 200         ;Multa de 200 centavos ou 2 reais por dia

; === DESCRITORES PADRÃO ===
STDIN               equ 0           ; Entrada padrão
STDOUT              equ 1           ; Saída padrão
STDERR              equ 2           ; Erro padrão

; === SYSCALLS LINUX 32 BITS ===
SYS_EXIT            equ 1
SYS_READ            equ 3
SYS_WRITE           equ 4
SYS_OPEN            equ 5
SYS_CLOSE           equ 6
SYS_TIME            equ 13
