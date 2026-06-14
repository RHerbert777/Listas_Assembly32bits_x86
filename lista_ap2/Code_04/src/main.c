#include <stdio.h>

extern int MAX_asm(a,b);

int main(){
    
    printf("Resultado: %d\n", MAX_asm(10, 20));

    return 0;
}