#include <stdio.h>
#include <stdlib.h>
// 翻转函数
void reserve(int *a, int left, int right)
{
    int temp;
    while (left < right)
    {
        temp = a[left];
        a[left] = a[right];
        a[right] = temp;
        --right;
        ++left;
    }
}
int main()
{
    int a[] = {5, 2, 4, 1, 7, 6, 8};
    int size = sizeof(a) / sizeof(a[0]);
    int k;
    if(scanf("%d", &k) != 1)
    {
        fprintf(stderr, "输入错误\n");
        return 1;
    }
    if (size>0)
    {
        k = k % size;
        if(k < 0)
        {
            k += size;
        }
    }
    printf("旋转前");
    for (int i = 0; i < size; ++i)
    {
        printf("%d ", a[i]);
    }
    printf("\n");
    reserve(a, 0, size - k - 1);
    reserve(a, size - k, size - 1);
    reserve(a, 0, size - 1);
    printf("旋转后");
    for (int i = 0; i < size; ++i)
    {
        printf("%d ", a[i]);
    }
    return 0;
}