section .data
    Array DW 1, 2, 3, 4, 5, 6, 7, 8, 9, 10
    Format_p DB "A soma dos elementos é: %d", 10, 0
    Tam equ 10 ;Tamanho do array

section .text
    global main
    extern printf
main:
    mov eax, 0     ;acm 
    mov ecx, Tam   ;tamanho 
    mov esi, Array ;Endereço array
    
    jmp loop_soma

loop_soma:

    add ax, word[esi] ;Word puxa exatamente 2 bytes, ou seja, um elemento do array

    add esi, 2  ;Avança para o próximo elemento do array (2 bytes, pois é um word)
    
    ;Controle de loop
    dec ecx 
    jnz loop_soma ;if ecx != 0
    
fim:

    push eax 
    push Format_p 
    call printf 
    add esp, 8 ;Limpa a pilha utilizada, 2 valores de 4 bytes 2x4=8

    mov eax, 0
    ret

; A ideia dessa questão é trabalhar com metade do registrador eax de 32 bits ja que estamos com DW
; que é somente 16 bits, zerar o eax e ir somando quando terminar imprimir não o ax de 16 bits
; mais o eax completo pois na função de printf o C entende que trabalhamos somente com metade
; do registrador, se colocarmos somente ax ocore erro de segmentação pois o formato esperado 
; para o print é 32bits enquanto passamos um registrador de somente 16.