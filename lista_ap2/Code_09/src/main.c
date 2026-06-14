#include <stdio.h>

extern void min_max(int a, int b, int c, int *pmin, int *pmax);

int main(void) {
    int mn, mx;
    min_max(5, 2, 8, &mn, &mx);
    printf("Min=%d   Max=%d\n", mn, mx);    /* Min=2   Max=8 */
    return 0;
}