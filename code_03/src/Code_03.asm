section .data
    ;formato da leitura, zero obrigatório para indicar o fim da string
    format_S db "%d %d", 0
    format_P  db "Seu valor é: %d",10,  0
section .bss
    ;Reservando espaço para as variáveis que serão lidas
    num1 resd 1
    num2 resd 1
section .text
    global main
    extern scanf
    extern printf
main:
    
    ;Empilhando os argumentos scanf("format, num1, num2")
    push num2        ;endereço da variável num2
    push num1        ;endereço da variável num1
    push format_S     ;endereço do formato de leitura
    
    ;Chama a função scanf para ler os valores
    call scanf     

    ;Limpa a pilha que foi utilizada, 3 valores de 4 bytes 3x4=12
    add esp, 12
    
    ;Movendo os valores para eax e ebx que 
    mov eax, [num1]
    mov ebx, [num2]
    ;Preciso desalocar num1 e num2 da memoria ? Não é automatico.

    ;Comparação
    cmp eax, ebx

    ;if equal make
    je equal
    ;if major make
    jg major 
    ;if minor make
    jl minor

equal:
    ;Empilhando os argumentos printf("format, num1")
    push eax
    push format_P
    call printf

    add esp, 8 ;Limpa a pilha utilizada, 2 valores de 4 bytes 2x4=8
    
    jmp fim_programa

major:
    push eax
    push format_P
    call printf
    
    add esp, 8 ;Limpa a pilha utilizada, 2 valores de 4 bytes 2x4=8

    jmp fim_programa

minor:
    push ebx
    push format_P
    call printf
    
    add esp, 8 ;Limpa a pilha utilizada, 2 valores de 4 bytes 2x4=8

    jmp fim_programa
fim_programa:
mov eax, 0
ret







