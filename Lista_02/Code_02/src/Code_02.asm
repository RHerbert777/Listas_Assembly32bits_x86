; a = (2 * b) + (c / 2) + 200

section .data
    format_p db "a = %d",10,0
    format_s db "%d",0

section .bss
    val_b resd 1 ;res reservar um espaço vazio "d" doble resd 
    val_c resd 1
    

section .text
    global main
    extern printf
    extern scanf

main:
    ;armazena valor b
    push val_b
    push format_s
    call scanf
    add  esp, 8

    ;armazena valor c
    push val_c
    push format_s
    call scanf
    add  esp, 8 

    ;chama a matematica
    call mat

    push eax
    push format_p
    call printf
    add esp, 8

    ;fim programa
    mov eax, 0 
    ret

mat:
    ;b*2
    mov eax, [val_b]
    mov ebx, 2
    mul ebx 
    mov [val_b], eax 

    ;c/2
    mov eax, [val_c]
    mov ebx, 2
    mov edx, 0 
    div ebx ;div o par eax:ebx 
    mov [val_c], eax 
    
    mov eax, [val_b] ; a =  (b*2)
    add eax, [val_c] ; a += (c/2)
    add eax, 200     ; a +=  200
    ret
