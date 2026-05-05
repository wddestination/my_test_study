#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
  // 请在此输入您的代码
  char ch[128] = {0};
  char str1[101];
  char str2[101];
  scanf("%s", str1);
  scanf("%s", str2);
  int i = 0, j = 0;
  while(str1[i] != '\0')
  {
    ch[(int)str1[i]]++;
    i++;
  }
  while(str2[j] != '\0')
  {
    ch[(int)str2[j]]--;
    j++;
  }
  for(int i = 0; i<128; i++)
  {
    if(ch[i] != 0)
    {
      printf("%c", i);
      return 0;
    }
  }
  return 0;
}