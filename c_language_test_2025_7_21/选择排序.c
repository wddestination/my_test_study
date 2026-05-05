#include <stdio.h>
#include <stdlib.h>
void Swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}
int main(int argc, char *argv[])
{
    // 请在此输入您的代码
    int num;
    scanf("%d", &num);
    int sort[101];
    for (int k = 0; k < num; k++)
    {
        scanf("%d", &sort[k]);
    }
    int i, j, min_idx;
    for (i = 0; i < num - 1; i++)
    {
        min_idx = i;
        for (j = i + 1; j < num; j++)
        {
            if (sort[min_idx] > sort[j])
            {
                min_idx = j;
            }
        }
        if (min_idx != i)
        {
            Swap(&sort[i], &sort[min_idx]);
        }
    }
    for (int k = 0; k < num; k++)
    {
        printf("%d ", sort[k]);
    }
    return 0;
}