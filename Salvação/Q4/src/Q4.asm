section .data
Format_S db "%d",0
Format_p db "| %d |",0
ld db "",10,0

section .bss
Orig resb 3

section .text
global main
extern scanf
extern printf

main:
    mov esi, 3
    mov ebx, Orig
    call FUN_ORIG

    mov esi, 3
    mov ebx, Orig
    call IMP_ORIG
    call ESPAÇO

    mov ecx, 2         
    mov ebx, Orig
    call Compara
    
    mov ecx, 2    ;chama novamente pois sei que no pior caso ordeno duas vezes     
    mov ebx, Orig ;para casos maiores teria que modificar a logica com um verificador 
    call Compara

    mov esi, 3
    mov ebx, Orig
    call IMP_ORIG
    call ESPAÇO

    mov eax, 0
    ret

FUN_ORIG:
    push ebx
    push Format_S
    call scanf
    add  esp, 8

    add ebx, 4

    dec esi
    jnz FUN_ORIG

    ret

IMP_ORIG:
    mov  eax, [ebx]
    push eax
    push Format_p
    call printf
    add  esp, 8

    add ebx, 4
    
    dec esi
    jnz IMP_ORIG

    ret

Compara:

    mov eax, [ebx]
    mov edx, [ebx + 4]
    
    ; Compara
    cmp eax, edx
    jle NT             

    mov [ebx], edx     
    mov [ebx + 4], eax 

NT:
    add ebx, 4         
    dec ecx            
    jnz Compara        

    ret

ESPAÇO:
    push ld
    call printf
    add esp, 4
    ret