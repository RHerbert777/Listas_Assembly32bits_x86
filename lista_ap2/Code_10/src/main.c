#include <stdio.h>

extern void bubble_sort(int *v, int n);

int main(void) {
    int arr[] = {5, 3, 8, 1, 4};
    
    bubble_sort(arr, 5);
    
    for (int i = 0; i < 5; i++)
        printf("%d ", arr[i]);    /* Saída esperada: 1 3 4 5 8 */
        
    printf("\n");
    return 0;
}