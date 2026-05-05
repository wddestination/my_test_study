// // 有 N件物品和一个容量是 V
// // 的背包。每件物品只能使用一次。

// // 第 i件物品的体积是 vi，价值是 wi 。
// // 求解将哪些物品装入背包，可使这些物品的总体积不超过背包容量，且总价值最大。
// // 输出最大价值。
// // 输入格式
// // 第一行两个整数，N，V
// // ，用空格隔开，分别表示物品数量和背包容积。
// // 接下来有 N行，每行两个整数 vi,wi ，用空格隔开，分别表示第 i件物品的体积和价值。
// // 输出格式
// // 输出一个整数，表示最大价值。

// // 数据范围
// // 0<N,V≤1000

// // 0<vi,wi≤1000
// // 输入样例
// // 4 5
// // 1 2
// // 2 4
// // 3 4
// // 4 5
// // 输出样例：
// // 8
// #include <stdio.h>

// #define MAX_N 1000
// #define MAX_V 1000

// int dp[MAX_V + 1]; // dp数组，表示容量为j的背包的最大价值

// int main()
// {
//     int N, V;
//     scanf("%d %d", &N, &V); // 输入物品数量和背包容量

//     for (int i = 0; i < N; i++)
//     {
//         int vi, wi;
//         scanf("%d %d", &vi, &wi); // 输入第i件物品的体积和价值

//         // 逆序遍历容量，避免重复使用同一物品
//         for (int j = V; j >= vi; j--)
//         {
//             dp[j] = dp[j] > dp[j - vi] + wi ? dp[j] : dp[j - vi] + wi;
//         }
//     }

//     printf("%d\n", dp[V]); // 输出最大价值
//     return 0;
// }
#include<stdio.h>
#define MAX_N 1000
#define MAX_V 1000
int dp[MAX_V + 1];
int main()
{
    int N,V;
    scanf("%d %d", &N, &V);
    for(int i=0; i<N; i++)
    {
        int vi, wi;
        scanf("%d %d", &vi, &wi);
        for(int j=V; j<vi; j--)
        {
            dp[j] = dp[j] > dp[j-vi] + wi ? dp[j] : dp[j-vi] + wi;
        }
       
    }
    printf("%d", dp[V]);
    return 0;
}