#include <stdio.h>
#include <stdlib.h>
#define Max(a, b) (a > b ? a : b)
int main(int argc, char *argv[])
{
    // 请在此输入您的代码
    int total_weight, N;
    scanf("%d %d", &total_weight, &N);
    int w[N + 1], v[N + 1];
    for (int i = 1; i <= N; i++)
    {
        scanf("%d %d", &w[i], &v[i]);
    }
    // 初始化dp数组
    int dp[total_weight + 1];
    for (int i = 0; i <= total_weight; i++)
    {
        dp[i] = 0;
    }
    // 填充dp数组
    for (int i = 1; i <= N; i++)
    {
        for (int j = w[i]; j <= total_weight; j++)
        {
            dp[j] = Max(dp[j], dp[j - w[i]] + v[i]);
        }
    }
    printf("%d", dp[total_weight]);
    return 0;
}