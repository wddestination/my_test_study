#include<stdio.h>
int main()
{
    int arr[] = {0, 1 ,2 ,3, 4, 5 ,6 ,7, 8, 9};
    int sz = sizeof(arr) / sizeof(arr[0]);
    printf("%d\n", &arr[sz - 1] - &arr[0]);
    printf("%d\n", sz);
    return 0;
}