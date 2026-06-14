#include <stdio.h>

extern int abs_val(a);

int main(){

    printf("|%d| = %d\n", -9 , abs_val(-9));

    return 0;
}