#include <stdio.h>

extern int conta_bit(unsigned int n);

int main(void){
    printf("Bits em 0b1011:%d\n",conta_bit(11));
    

    return 0;
}