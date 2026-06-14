#include <stdio.h>

extern void troca_asm(int *a,int *b);

//Se parsarmos valores para o asm ele tratara como valor
//Se pasarmos ponteiros a pilha sera composta por ponteiros
int main(void){
    int a = 10;
    int b = 20;
    
    troca_asm(&a,&b);

    printf("A = %d B = %d", a, b);

    return 0;
}