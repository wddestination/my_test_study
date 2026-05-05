#include<stdio.h>
#include<stdlib.h>
int main()
{
  int insort[101];
  int num;
  scanf("%d", &num);
  for(int i=0; i<num; i++)
  {
    scanf("%d", &insort[i]);
  }
  int key;
  int i,j;
  for(i=1; i<num; i++)
  {
    key = insort[i];
    j = i - 1;
    while(j >= 0 && insort[j] > key)
    {
      insort[j + 1] = insort[j];
      j = j - 1;
    }
    insort[j+1] = key;
  }
  for(int k=0; k<num; k++)
  {
    printf("%d", insort[k]);
  }

  return 0;
}