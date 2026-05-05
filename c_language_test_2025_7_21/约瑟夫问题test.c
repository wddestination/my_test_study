#include<stdio.h>
#define MaxSize 100
void josephus(int n, int m)
{
    int p[MaxSize];
    int i, j ,t;
    t = 0;
    for(i=0; i<n; i++)
    {
        p[i] = i + 1;
    }
    for(i=n; i>=1; i--)
    {
        t = (t + m - 1) % i;
        printf("%d ", p[t]);
        for(j = t; j <= i-2; j++)
        {
            p[j] = p[j+1];
        }
    }
}