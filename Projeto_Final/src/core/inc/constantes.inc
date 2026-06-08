; Chamadas de Sistema (Syscalls)
%define SYS_EXIT  1
%define SYS_READ  3
%define SYS_WRITE 4
%define SYS_OPEN  5
%define SYS_CLOSE 6

; Flags de Arquivo (sys_open)
%define O_RDONLY  0  ;*READ ONLY apenas leia o Arquivo
%define O_WRONLY  1  ;*WRITE ONLY apenas escreva no arquvio
%define O_RDWR    2  ;*Leitura e escrita ao mesmo tempo
;União de chamada que permite: 
;o arquivo existe? senão crie um
;o existe um arquivo? substitua o que existe
%define O_CREAT_TRUNC 0x241 

; Permissões de Arquivo
%define PERM_FILE 0644q