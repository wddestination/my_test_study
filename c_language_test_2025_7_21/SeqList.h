#define N 10
#include<stdio.h>
#include<stdlib.h>
typedef int ElemList;
typedef struct SeqList
{
    ElemList *a;
    int length;
    int capacity;
}SL;
void SeqListPushback(SL *ps, ElemList n);
void ListInit(SL *ps);
void SeqListPopBack(SL *ps);
void SeqListPushFront(SL *ps, ElemList n);
void SeqListPopFront(SL *ps);
void GetElem(SL *ps, int i, ElemList **e);
void LocateElem(SL *ps, ElemList e);