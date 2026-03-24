; Codigo que implementa a = b + c + 100 onde, b e c seram definidos pelo usuario.
section .data
  b DB 2
  c DB 3
    
section .text
    global main

main:
    xor eax, eax
    mov al, 100

    add al, [b]
    add al, [c]

    mov eax, 1       ; Syscall 1 é o sys_exit
    mov ebx, 0       ; Código de erro 0 (Tudo ocorreu bem)
    int 0x80
