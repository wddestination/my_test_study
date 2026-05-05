import os
import sys

# 请在此输入您的代码
total_weight, N = map(int, input().split())
#设置两个数组，重量数组，价值数组
w = [0]
v = [0]
#输入数据到两个数组
for i in range(N):
  #将输入数据用空格分开
  W,V = map(int, input().split())
  #将W，V添加到列表中
  w.append(W)
  v.append(V)
#创建一个二维数组，用0填充
dp = [[0] * (total_weight + 1) for _ in range(N + 1)]
#填充dp表
for i in range(1,N+1):
  for j in range(1,total_weight+1):
    if w[i] > j:
      dp[i][j] = dp[i-1][j]
    else:
      dp[i][j] = max(dp[i-1][j], dp[i-1][j-w[i]] + v[i])
#输出最大背包价值
print(dp[N][total_weight])
