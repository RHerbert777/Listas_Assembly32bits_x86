#include <stdio.h>

extern int soma_array(int *v, int n);

int main(void) {
    int arr[] = {10, 20, 30, 40, 50};
    
    printf("Soma : %d\n", soma_array(arr, 5));
    
    return 0;

}