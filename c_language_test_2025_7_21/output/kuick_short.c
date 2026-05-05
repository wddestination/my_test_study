// #include<stdio.h>

// // 快速排序函数（修正后版本）
// void quick_sort(int arr[], int start, int end)
// {
//     if(start >= end)
//         return;
//     int right = end;
//     int left = start;
//     int pivot = arr[start];  // 修正1：变量名拼写错误（原piovd → pivot）
//     while(left < right)
//     {
//         // 右指针向左找第一个 ≤ pivot 的元素（原逻辑正确，但需明确条件）
//         while(left < right && arr[right] > pivot)  // 修正2：明确循环条件（仅当元素>pivot时左移）
//         {
//             right--;
//         }
//         if(left < right)  // 修正3：添加条件判断（避免left==right时赋值）arr[left] = arr[right];  // 将小值移到左半区（此时arr[right] ≤ pivot）
//         {
//             arr[left] = arr[right];  // 将小值移到左半区（此时arr[right] ≤ pivot）
//             left++;  // 左指针右移
//         }

//         // 左指针向右找第一个 ≥ pivot 的元素（原条件arr[left]<pivot可能导致跳过等于pivot的情况）
//         while(left < right && arr[left] <= pivot)  // 修正3：条件改为< pivot（避免等于时提前停止）
//         {
//             left++;
//         }
//         if(left < right)  // 修正3：添加条件判断（避免left==right时赋值）arr[right] = arr[left];  // 将大值移到右半区（此时arr[left] ≥ pivot）
//         {
//             arr[right] = arr[left];  // 将大值移到右半区（此时arr[left] ≥ pivot）
//             right--;  // 右指针左移
//         }
//     }
//     arr[left] = pivot;  // 修正4：基准值归位（原arr[right] = pivot，因left==right，两者等价）

//     // 递归排序左右子区间（原right+1逻辑不清晰，改为left+1更直观）
//     quick_sort(arr, start, left - 1);       // 左半区：start 到 left-1
//     quick_sort(arr, left + 1, end);         // 修正5：右半区改为 left+1 到 end（原right+1）
// }

// int main()
// {
//     int arr[] = {2, 8, 22, 4, 1, 6, 5};

//     quick_sort(arr, 0 ,sizeof(arr) / sizeof(arr[0])- 1);  // 调用正确（结束索引为数组长度-1）
//     int len = (int)sizeof(arr) / sizeof(arr[0] );
//     for(int i=0; i<len; i++)
//     {
//         printf("%d ", arr[i]);  // 预期输出：1 2 4 5 6 8 22
//     }
//     return 0;
// }
#include <stdio.h>
void kuick_short(int *arr, int start, int end)
{
    int left = start;
    int right = end;
    int povid = arr[left]; // 问题1：变量名建议为pivot，povid为拼写错误，但不影响功能
    if (left >= right)
        return;
    // 问题2：递归出口条件没问题
    while (left < right)
    // 问题3：这里应为while(left < right)，否则left==right时会多做一次循环，可能导致越界或死循环
    {
        while (left < right && arr[right] > povid)
        {
            right--;
        }
        if (left < right)
        {
            arr[left] = arr[right]; // 问题4：这里应该是arr[left] = arr[right]，否则会破坏原数组内容
            left++;
        }
        while (left < right && arr[left] < povid)
        {
            left++;
        }
        if (left < right)
        {
            arr[right] = arr[left];
            right--;
        }
    }
    arr[left] = povid;                // 问题5：此处应为arr[left] = povid，归位基准值
    kuick_short(arr, start, left - 1); // 问题6：递归区间有歧义，left和right此时未必相等，建议统一用left
    kuick_short(arr, right + 1, end);  // 问题7：同上，递归区间建议为kuick_short(arr, left + 1, end)
}
int main()
{
    int n;
    scanf("%d", &n);
    int arr[n];
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }
    kuick_short(arr, 0, n - 1); // 问题8：这里end参数应为n-1，否则会越界
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    };
    return 0;
}