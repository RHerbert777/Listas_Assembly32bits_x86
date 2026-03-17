#include <stdio.h>

int main() {
    int acm=1;
    int s=2;

    while (s <= 100){
        acm += s;
        s++;
    }
   
    printf("%d\n",acm);
   
    return 0;
}