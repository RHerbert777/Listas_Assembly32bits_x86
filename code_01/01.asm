section .data
  acm DD 1
  s   DD 2
    
section .text
    global main

main:;inicio da main
  
  ;Movendo para acumuladores
  mov eax, [acm]
  mov ebx, [s]
  
  loop_ini:        ;lebel que marca o fim do loop----------------------------
   
    cmp ebx, 101   ;comparo ebx com 100
    jge loop_fin   ;se eax >= vou para o final do loop

    add eax, ebx   ;Faço eax = eax + s 
    mov [acm], eax ;Colocando na memoria antes de imprimir
    inc ebx        ;Incremento ebx



    jmp loop_ini   ;Salta para o inicio do codigo incondicionalmente
  loop_fin:        ;lebel que marca o fim do loop ---------------------------

    ;Siscall para printar --------------------------------------------------
    ;Salvando em pilha para não perder
    push eax
    push ebx

    mov eax, 0x04  ;write 0x04
    mov ebx, 1     ;Aqui dizemos ao SO que se trata de um arquivo de leitura 
    mov ecx, acm   ;endereço da variavel
    mov edx, 4     ;Ate onde o SO vai imprimir
    int 0x80       ;Imprime na tela

    pop ebx 
    pop eax
    
  mov eax, 1       ; Syscall 1 é o sys_exit
  mov ebx, 0       ; Código de erro 0 (Tudo ocorreu bem)
  int 0x80