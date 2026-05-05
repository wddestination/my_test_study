#include <stdio.h>
#include <stdlib.h>
typedef int ElemType;
typedef struct SqList
{
    int length;
    ElemType *date;
} SqList;
void fun(SqList **L, ElemType a, int x, int y)
{
    int i = 0, k = 0;
    for (i = 0; i < (*L)->length; i++)
    {
        if ((*L)->date[i] > y || (*L)->date[i] < x)
        {
            (*L)->date[k] = (*L)->date[i];
            k++;
        }
        (*L)->length = k;
    }
}
void ListInsert(SqList **SL, ElemType x)
{
    int low, high = (*SL)->length;
    int mid = (high + low) / 2;
    while (low <= high)
    {
        if ((*SL)->date[mid] <= x)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }
    for(int j=(*SL)->length; j<low; j--)
    {
        (*SL)->date[j] = (*SL)->date[j-1];

    }
    (*SL)->date[low] = x;
    (*SL)->length++;
}
