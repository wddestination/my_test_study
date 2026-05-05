#include<stdio.h>
#include<stdlib.h>
typedef int ElemType;
typedef struct SqList
{
    ElemType *date;
    int length;
}SqList;
void adjust_neg_forward(SqList **SL)
{
    ElemType *temp = (SqList*)malloc(sizeof(SqList));
    ElemType k1 = 0, k2 = (*SL)->length -1;
    for(int i=0; i<(*SL)->length; i++)
    {
        if((*SL)->date[i] < 0)
        {
            temp->date[k1++] = (*SL)->date[i];
        }
        else{

        }
    }
}