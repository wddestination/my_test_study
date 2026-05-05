#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
  // 请在此输入您的代码
  
  int n, m;
  scanf("%d %d", &n, &m);
  int A[n], B[n-m];
  //输入数组数据
  for(int i=0; i<m; i++)
  {
    scanf("%d ", &A[i]);
  }
  for(int j=0; j<n-m; j++)
  {
    scanf("%d ", &B[j]);
  }
  //设置三个数组末指针
  int i = m - 1;//A数组末指针
  int j = n - m - 1;
  int k = n - 1;//数组A数据指针
  //进行数据数组合并
  while(i >= 0 && j >= 0 )
  {
    if(A[i] > B[j])
    {
      A[k] = A[i];
      i--;
    }
    else
    {
      A[k] = B[j];
      j--;
    }
    k--;
  }
  //将B数组剩下的元素全部填入到A
  while(j > 0)
  {
    A[k] = B[j];
    k--; j--;
  }
  for(int i=0; i<n; i++)
  {
    printf("%d ", A[i]);
  }
  return 0;
}