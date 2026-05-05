#include <stdio.h>
#include <stdlib.h>

void Swap(int *a, int *b)
{
    int temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

int main()
{
    int sort[101];
    int num;
    scanf("%d", &num);

    for (int i = 0; i < num; i++)
    {
        scanf("%d", &sort[i]);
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
            Swap(&sort[min_idx], &sort[i]);
        }
    }

    for (int k = 0; k < num; k++)
    {
        printf("%d ", sort[k]);
    }

    return 0;
}