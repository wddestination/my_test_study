#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// 辅助函数：交换两个元素
void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

// 辅助函数：判断是否可以交换
// 用于去重，确保当前数字没有在之前出现过
bool canSwap(int *nums, int start, int current)
{
    for (int i = start; i < current; i++)
    {
        if (nums[i] == nums[current])
        {
            return false; // 如果当前数字在之前已经出现过，则不能交换
        }
    }
    return true;
}

// 回溯函数：生成所有排列
// nums: 输入数组
// numsSize: 数组大小
// start: 当前排列的起始位置
// result: 存储所有排列的结果数组
// returnSize: 当前排列的数量
// temp: 临时数组，用于存储当前排列
void backtrack(int *nums, int numsSize, int start, int **result, int *returnSize, int *temp)
{
    if (start == numsSize)
    {
        // 当排列完成时，记录当前排列
        result[*returnSize] = (int *)malloc(numsSize * sizeof(int));
        for (int i = 0; i < numsSize; i++)
        {
            result[*returnSize][i] = nums[i];
        }
        (*returnSize)++; // 增加排列数量
        return;
    }

    for (int i = start; i < numsSize; i++)
    {
        // 去重处理，确保不会生成重复的排列
        if (!canSwap(nums, start, i))
        {
            continue;
        }

        // 选择当前数字
        swap(&nums[start], &nums[i]);
        backtrack(nums, numsSize, start + 1, result, returnSize, temp);
        // 撤销选择（回溯）
        swap(&nums[start], &nums[i]);
    }
}

// 主函数：生成所有不重复的排列
// nums: 输入数组
// numsSize: 数组大小
// returnSize: 返回排列的数量
// returnColumnSizes: 每个排列的列大小
int **permuteUnique(int *nums, int numsSize, int *returnSize, int **returnColumnSizes)
{
    // 初始化结果数组
    int **result = (int **)malloc(1000 * sizeof(int *));    // 假设最多有 1000 个排列
    *returnSize = 0;                                        // 初始化排列数量为 0
    *returnColumnSizes = (int *)malloc(1000 * sizeof(int)); // 存储每个排列的列大小

    // 排序数组，便于去重
    for (int i = 0; i < numsSize - 1; i++)
    {
        for (int j = 0; j < numsSize - i - 1; j++)
        {
            if (nums[j] > nums[j + 1])
            {
                swap(&nums[j], &nums[j + 1]);
            }
        }
    }

    // 临时数组（可选，用于存储当前排列）
    int *temp = (int *)malloc(numsSize * sizeof(int));
    backtrack(nums, numsSize, 0, result, returnSize, temp);

    // 设置每个排列的列大小
    for (int i = 0; i < *returnSize; i++)
    {
        (*returnColumnSizes)[i] = numsSize;
    }

    free(temp); // 释放临时数组
    return result;
}

// 测试函数
int main()
{
    int nums[] = {1, 2, 3};                        // 输入数组
    int numsSize = sizeof(nums) / sizeof(nums[0]); // 数组大小
    int returnSize;                                // 存储排列的数量
    int *returnColumnSizes;                        // 存储每个排列的列大小

    // 生成所有排列
    int **result = permuteUnique(nums, numsSize, &returnSize, &returnColumnSizes);

    // 输出结果
    printf("[\n");
    for (int i = 0; i < returnSize; i++)
    {
        printf("  [");
        for (int j = 0; j < returnColumnSizes[i]; j++)
        {
            printf("%d", result[i][j]);
            if (j < returnColumnSizes[i] - 1)
            {
                printf(",");
            }
        }
        printf("]");
        if (i < returnSize - 1)
        {
            printf(",");
        }
        printf("\n");
        free(result[i]); // 释放内存
    }
    printf("]\n");

    free(result);            // 释放结果数组
    free(returnColumnSizes); // 释放列大小数组
    return 0;
}