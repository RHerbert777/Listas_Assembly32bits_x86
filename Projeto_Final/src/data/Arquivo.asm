%include "src/core/inc/constantes.inc"

section .data
    arquivo_db db "banco_biblioteca.bin", 0

section .bss
    ; (28.000 Bytes contínuos)
    ; banco_alunos = 100 x 156 bytes (15.600 bytes)
    ; banco_livros = 100 x 124 bytes (12.400 bytes)
    global banco_alunos
    global banco_livros

    banco_alunos resb 15600   
    banco_livros resb 12400  

section .text
    global carregar_dados
    global salvar_dados

carregar_dados:
    push ebp
    mov ebp, esp
    push ebx             

    ; 1. OPEN
    mov eax, SYS_OPEN
    mov ebx, arquivo_db  
    mov ecx, O_RDONLY    
    mov edx, 0           
    int 0x80             

    cmp eax, 0
    jl .fim_carregar

    mov ebx, eax         

    ; 2. READ (Lê os 28.000 bytes)
    mov eax, SYS_READ
    mov ecx, banco_alunos
    mov edx, 28000       ; NOVO TAMANHO DA ARQUITETURA
    int 0x80

    ; 3. CLOSE 
    mov eax, SYS_CLOSE
    int 0x80

.fim_carregar:
    pop ebx
    mov esp, ebp
    pop ebp
    ret

salvar_dados:
    push ebp
    mov ebp, esp
    push ebx             

    ; 1. OPEN (Criar e Sobrescrever)
    mov eax, SYS_OPEN
    mov ebx, arquivo_db
    mov ecx, O_CREAT_TRUNC 
    mov edx, PERM_FILE       
    int 0x80

    cmp eax, 0
    jl .fim_salvar       

    mov ebx, eax         

    ; 2. WRITE (Grava os 28.000 bytes)
    mov eax, SYS_WRITE
    mov ecx, banco_alunos
    mov edx, 28000       ; NOVO TAMANHO DA ARQUITETURA
    int 0x80

    ; 3. CLOSE
    mov eax, SYS_CLOSE
    int 0x80

.fim_salvar:
    pop ebx
    mov esp, ebp
    pop ebp
    ret