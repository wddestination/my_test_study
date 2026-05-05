import os
import sys

# 请在此输入您的代码
input_data = sys.stdin.read().split()
n = input_data[0]
m = input_data[1]
#输入数组数据
A = [int(x) for x in input_data[2:2+(m+1)]]
B = [int (x) for x in input_data[m+2: (m+2) + (n-m+1)]]
#将数组A拓展到n
A = [0] * (n-m)
#定义三个指针
i = m - 1
j = n - m - 1
k = n - 1
#将B数组数据从后往前插入A数组

while i >0  and j >0 :
  if A[i] > B[j]:
    A[k] = A[i]
    i-=1
  else:
    A[k] = B[j]
    j-=1
  k-=1
#添加B中剩余元素
while j >= 0 :
  A[k] = B[j]
  k-=1
  j-=1
print("".join(map(str, A)))