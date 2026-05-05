#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
  // 请在此输入您的代码
  unsigned num[101];
  int len;
  int sum;
  scanf("%d", &len);
  int search[2];
  int m = 2 * len - 1;
  int flag = 1;
  for(int i = 0; i<len; i++)
  {
    scanf("%d", &num[i]);
  }
  scanf("%d", &sum);
  for(int i = 0; i<len; i++)
  {
    for(int j=i+1; j<len; j++)
    {
      if(num[i] + num[j] == sum && m > (i + j))
      {
        search[0] = i;
        search[1] = j;
        m = i + j;
        flag = 0;
      }

    }
  }
  if(flag == 1)
  {
    printf("%d %d", len-1, len);
  }
  else
  {
    for(int i=0; i<2; i++)
    {
      printf("%d ", search[i]);
    }
  }

  return 0;
}