section .data
format_p db "| %d |",0
format_nl db 10,0
vet dd 10, 20, 30, 40

section .text
global main
extern printf

main:
  mov ebx, vet 
  mov esi, 12
  mov ecx, 3
  
  mov eax, [ebx + esi]
  
  call rotacao 

  mov ebx, vet
  mov ecx, 4
  call imp

  push format_nl
  call printf
  add esp, 4

  mov eax, 0
  ret

rotacao:
  mov edx, [ebx + esi - 4]
  mov [ebx + esi], edx
  sub esi, 4
  dec ecx
  jnz rotacao
  
  mov [ebx], eax
  ret

imp:
  mov eax, [ebx]
  
  push ecx
  push eax
  push format_p
  call printf
  add esp, 8
  pop ecx
  
  add ebx, 4
  dec ecx
  jnz imp
  ret