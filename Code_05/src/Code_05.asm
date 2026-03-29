section .data
    Val DD 1000
    val_format dw "%d", 10, 0

section .bss
  ; Variáveis sem valor inicial
    

section .text
    global main
    extern printf
main:

    jmp loop_ini

loop_ini:
    ;Condição de saida do loop
    mov ecx, [Val]  ; Carrega o valor de Val para o registrador ecx
    cmp ecx, 1999
    jge loop_fim ;if ecx >= 2000

    mov eax, ecx ; dividendo (numero a ser dividido)

    mov edx, 0   ; Garantindo que o registrador edx esteja limpo para a divisão

    mov ebx, 11  ; divisor (numero pelo qual se quer dividir)

    div ebx      ; procesador faz edx:eax / ebx, resultado em eax e resto em edx

    cmp edx, 5
    jz print_val 
    
    jmp inc
print_val:  ;macro printar valor  

    push ecx
    push val_format
    call printf
    add esp, 8
    jmp inc

inc:    ;Macro de incremento
    inc dword [Val] ; Incrementa Val para a próxima iteração
    jmp loop_ini

loop_fim:
    
    mov eax, 0
    ret