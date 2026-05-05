#include <stdio.h>
#include <stdlib.h>
#include<string.h>
void quick_sort(int *arr, int left, int right)
{
  int l = left;
  int r = right;
  if(l >= r)
  {
    return;
  }
  int pivot = arr[l];
  while(l < r)
  {
    
    while(l < r && pivot < arr[r])
    {
      r--;
    }
    if(l < r)
    {
      arr[l] = arr[r];
      l++;
    }
    while(l < r && pivot > arr[l])
    {
      l++;
    }
    if(l < r)
    {
      arr[r] = arr[l];
      r--;
    }
  }
  arr[l] = pivot;
  quick_sort(arr, left, r-1);
  quick_sort(arr, l+1, right);
}
int main(int argc, char *argv[])
{
  // 请在此输入您的代码
  int arr[101];
  int num;
  scanf("%d", &num);
  for(int i=0; i<num; i++)
  {
    scanf("%d", &arr[i]);
  }
  int left = 0;
  int right = num - 1;
  quick_sort(arr, left, right);
  for(int i=0; i<num; i++)
  {
    printf("%d ", arr[i]);
  }
  return 0;
}