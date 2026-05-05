#include <stdio.h>
#include <stdlib.h>
int Max(int a, int b)
{
  if(a>b)
  return a;
  else
  {
    return b;
  }


}
int main(int argc, char *argv[])
{
  // 请在此输入您的代码
  int total_weight;//背包的容量
  int N;//物品的总数量
  scanf("%d %d", &total_weight, &N);
  int w[N], v[N];//设置重量数组，价值数组
  for(int i=1; i<N; i++)
  {
    scanf("%d %d", &w[i], &v[i]);
  }
  int dp[N+1][total_weight+1];
  for(int i=1; i<=N; i++)
  {
    for(int j=0; j<=total_weight; j++)
    {
      if(w[i] > j)
      {
        dp[i][j] = dp[i-1][j];
      }
      else{
        dp[i][j] = Max(dp[i-1][j], dp[i-1][j-w[i]] + v[j]);
      }
    }
  }
  printf("%d", dp[N][total_weight]);
  return 0;
}
/*#include <stdio.h>

// 求最大值的宏函数
#define MAX(a, b) ((a) > (b) ? (a) : (b))

int main() {
    int total_weight, N;
    scanf("%d %d", &total_weight, &N);
    
    // 定义物品重量和价值数组 (从下标1开始存储，方便理解)
    int w[N+1], v[N+1];
    
    // 输入数据
    for (int i = 1; i <= N; i++) {
        scanf("%d %d", &w[i], &v[i]);
    }
    
    // 定义DP数组 dp[i][j] 表示前i个物品，容量为j时的最大价值
    // 为了节省空间，这里使用了二维数组，大小为 (N+1) x (total_weight+1)
    int dp[N+1][total_weight+1];
    
    // 初始化：当没有物品时，价值为0
    for (int j = 0; j <= total_weight; j++) {
        dp[0][j] = 0;
    }
    
    // 填充DP表
    for (int i = 1; i <= N; i++) {
        for (int j = 0; j <= total_weight; j++) {
            // 如果当前物品重量超过背包容量，只能不选
            if (w[i] > j) {
                dp[i][j] = dp[i-1][j];
            } else {
                // 选择价值更大的方案：不选当前物品 vs 选当前物品
                dp[i][j] = MAX(dp[i-1][j], dp[i-1][j - w[i]] + v[i]);
            }
        }
    }
    
    // 输出结果：前N个物品，容量为total_weight时的最大价值
    printf("%d\n", dp[N][total_weight]);
    
    return 0;
}*/
