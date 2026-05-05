#include<stdio.h>
typedef int Elemtype; 
typedef struct List
{
    /* data */
    int *date;
    Elemtype length;
}SqList;

void UnionList(SqList *LA, SqList *LB, SqList **LC)
{
    /* data */
    int i=0, j=0,k=0;
    (*LC)->date = (int *)malloc((LA->length + LB->length) * sizeof(int));
    if ((*LC)->date == NULL) {
        printf("内存分配失败\n");
        free(*LC);
        return;
    }
    while(i< LA -> length && j< LB ->length)
    {
        if(LA ->date[i] < LB ->date[j])
        {
            (*LC) ->date[k] = LA ->date[i];
            i++,k++;
        }
        else
        {
            (*LC) ->date[k] = LB ->date[j];
            j++,k++;
        }
    }
    while (i< LA ->length)
    {
        /* code */
        (*LC) ->date[k] = LA ->date[i];
        i++,k++;
    }
    while(j< LB ->length)
    {
        (*LC) ->date[k] = LB ->date[j];
        j++,k++;
    }
    (*LC)->length = k;
    for(int s=0; s<(*LC) ->length; s++)
    {
        printf("%d ", (*LC )->date[s]);
    }
};

