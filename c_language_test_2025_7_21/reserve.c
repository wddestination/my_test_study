#include <stdio.h>
#include <stdlib.h>

// 反转数组区间 [left, right]
void reserve(int *a, int left, int right)
{
    int temp;
    while (left < right)
    {
        temp = a[left];
        a[left] = a[right];
        a[right] = temp;
        left++;  // 必须移动指针，否则会死循环
        right--; // 必须移动指针
    }
};

int main()
{
    int a[] = {4, 2, 7, 5, 9, 1, 3, 6};
    int n = sizeof(a) / sizeof(a[0]);
    int k;
    // 读入要右移的位数
    if (scanf("%d", &k) != 1)
    {
        fprintf(stderr, "输入错误\n");
        return 1;
    }

    // 规范化 k，避免 k 大于 n 或为负
    if (n > 0)
    {
        k = k % n;
        if (k < 0)
            k += n; // 支持负数表示向左移
    }

    // 打印原数组（便于验证）
    printf("原数组: ");
    for (int i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\n");

    if (n > 0 && k != 0)
    {
        // 常见三次翻转法实现右移 k 步：
        // 1. 反转前 n-k 元素（0..n-k-1）
        // 2. 反转后 k 元素（n-k..n-1）
        // 3. 反转整个数组（0..n-1）
        reserve(a, 0, n - k - 1);
        reserve(a, n - k, n - 1);
        reserve(a, 0, n - 1);
    }

    // 打印结果
    printf("旋转后: ");
    for (int i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\n");

    return 0;
}