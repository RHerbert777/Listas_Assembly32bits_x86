section .data
    Format_S db "A soma eh: %d", 10, 0   ; Nosso texto do printf

section .text
    global main
    extern printf

main:
    ; int a = 5;
    mov eax, 5
    
    ; int b = 2;
    mov ebx, 2
    
    ; int soma = a + b;
    add eax, ebx        ; O EAX agora guarda o valor 7
    
    ; printf("A soma eh: %d", soma);
    push eax            ; Empilha o resultado (7)
    push Format_S       ; Empilha o formato da string
    call printf         ; Imprime na tela
    add esp, 8          ; Limpa a pilha (2 argumentos x 4 bytes)
    
    ; return 0;
    mov eax, 0
    ret