#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
  // 请在此输入您的代码
  int n;
  scanf("%d", &n);
  int nums[1001];
  for(int i=0; i<n; i++)
  {
    scanf("%d ", &nums[i]);
  }
  int dp[n];//以i结尾最大子序列
  for(int i=0; i<n; i++)
  {
    dp[i] = 1;
  }
  int parent[n] = {-1};//以i结尾的最大子序列下标
  for(int i=0; i<n; i++)
  {
    parent[i] = -1;
  }
  int max_len = 1;//最大子序列长度
  int max_index = 0;//最大·子序列下标
  //动态规划
  int i, j;
  for(i=0; i<n; i++)
  {
    for(j=0; j<i; j++)
    {
      if(nums[i] > nums[j])
      {
        if(dp[i] < dp[j] + 1)
        {
          dp[i] = dp[j] + 1;
          parent[i] = j;
        }
      }
    }
    if(dp[i] > max_len)
    {
      max_index = i;
      max_len = dp[i];
    }
  }
  //利用下标回溯找出最大子序列
  int curr = max_index;
  int result[n];
  int k=0;
  while(curr != -1)
  {
    
    result[k++] = nums[curr];
    curr = parent[curr];
  }
  for(int j=k-1; j>=0; j--)
  {
    printf("%d ", result[j]);
  }
  return 0;
}