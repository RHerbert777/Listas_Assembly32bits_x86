section .data
  


section .text
    extern printf
    global devolver_livro_asm

devolver_livro_asm:
    enter 0,0
    push ebx

    ;*Procurar matricula


.fim:
    pop ebx
    leave
