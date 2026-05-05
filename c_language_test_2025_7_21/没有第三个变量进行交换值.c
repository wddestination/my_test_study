#include <stdio.h>
int main()
{
    int a, b;
    a = 3;
    b = 6;
    a = a ^ b;
    b = a ^ b;
    a = a ^ b;
    printf("a = %d , b = %d\n", a, b);
}
