section .data
  acm DD 1 ; Variável para acumular a soma
  Format_P DB "O valor e: %d", 10, 0

section .text
    global main
    extern printf
main:;inicio da main
  
  ;Movendo para acumuladores
  mov eax, 0 
  mov ebx, [acm]
  
loop_ini:        ;lebel que marca o fim do loop----------------------------
   
    cmp ebx, 101   ;comparo ebx com 100
    jge loop_fin   ;se eax >= vou para o final do loop

    add eax, ebx ;Faço eax = eax + s onde s é o valor de ebx
    inc ebx        ;Incremento ebx

    jmp loop_ini   ;Salta para o inicio do codigo incondicionalmente
loop_fin:          ;lebel que marca o fim do loop ---------------------------

  push eax      ;Empilha valor
  push Format_P ;Empilha foramto
  call printf   ;chama a função printf
  add esp, 8    ;devolve o espaço da pilha (2 argumentos * 4 bytes cada)
    
mov eax, 0
ret       ; Syscall 1 é o sys_exit
