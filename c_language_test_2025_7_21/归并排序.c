#include <stdio.h>
#include <stdlib.h>
void merge(int left, int right, int mid, int arr[])
{
  //计算两个数组大小
  int n1 = mid - left + 1;
  int n2 = right - mid;
  //建立两个临时数组
  int L[n1], R[n2];
  //拷贝数据到临时数组
  for(int i=0; i<n1; i++)
  {
    L[i] = arr[left + i];
  }
  for(int j=0; j<n2; j++)
  {
    R[j] = arr[mid + j + 1];
  }
  //进行数据归并
  int i = 0, j = 0, k = left;
  while(i<n1 && j < n2)
  {
    if(L[i] < R[j])
    {
      arr[k] = L[i];
      i++;
    }
    else
    {
      arr[k] = R[j];
      j++;
    }
    k++;
  }
  //将剩余数据进行添加
  while(i < n1)
  {
    arr[k] = L[i];
    i++;k++;
  }
  while(j < n2)
  {
    arr[k] = R[j];
    j++;k++;
  }
}
void mergeSort(int arr, int left, int right)
{
  if(left < right)
  {
    //计算中点位
  int mid = left + (right - left) / 2;
  //进行左边递归
  mergeSort(arr, left, mid);
  //进行右边递归
  mergeSort(arr, mid+1, right);
  }
}

int main(int argc, char *argv[])
{
  // 请在此输入您的代码
  int n;
  scanf("%d", &n);
  int arr[101];
  for(int i=0; i<n; i++)
  {
    scanf("%d ", &arr[i]);
  }
  mergeSort(arr, 0, n-1);
  for(int i=0; i< n; i++)
  {
    printf("%d ", arr[i]);
  }
  return 0;
}