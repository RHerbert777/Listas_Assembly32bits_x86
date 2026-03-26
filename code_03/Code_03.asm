;Problema: Escreva um programa que leia duas constantes numéricas inteiras e imprima o maior dentre os dois
;números informados. Se os valores forem iguais, o programa pode imprimir qualquer uma das variá-
;veis.

section .data
    ;formato da leitura, zero obrigatório para indicar o fim da string
    format db "%d %d", 0

selection .bss
    ;Reservando espaço para as variáveis que serão lidas
    num1 resd 1
    num2 resd 1
section .text
    global main
    extern scanf
    extern printf
main:
    
    push num2        ;endereço da variável num2
    push num1        ;endereço da variável num1
    push format      ;endereço do formato de leitura
    call scanf       ;chama a função scanf para ler os valores


    ; Retorna 0 no acumulador para finalizar
    mov eax, 0
    ret










