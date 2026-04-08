section .data
  Format_P db "Valor: %d", 10 , 0   


section .text
    global main
    extern printf
main:

; Initialize variables -----------------------------------------
    
    mov eax, 0
    mov ecx, 1
    
    call Loop ;eac acumulador / ecx contador 
    
Loop:
    
    ;if ecx >= 100, jump to main
    cmp ecx, 100
    jge fim

    ;if ecx == par, jump to par
    test ecx , 1
    jz par

    inc ecx
    jmp Loop

par:
    add eax, ecx
    inc ecx
    jmp Loop


fim:
; print result -------------------------------------------------
    push eax
    push Format_P
    call printf
    add esp, 8
    
    mov eax, 1          ; syscall: sys_exit
    xor ebx, ebx        ; status: 0
    int 0x80