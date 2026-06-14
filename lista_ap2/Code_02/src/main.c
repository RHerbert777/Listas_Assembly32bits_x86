#include <stdio.h>

extern int dobro_asm(a);

int main(){

    int resultado = dobro_asm(10);

    printf("Resultado: %d\n", resultado);

    return 0;
}