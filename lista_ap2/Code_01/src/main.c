#include <stdio.h>

extern int soma_asm(a,b);

int main(){

    int resultado = soma_asm(3, 7);

    printf("Resultado: %d\n", resultado);

    return 0;
}