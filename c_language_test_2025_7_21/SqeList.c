#include "SeqList.h"
void ListInit(SL *ps)
{
    ps->a = NULL;
    ps->length = ps->capacity = 0;
}

void SeqListPushback(SL **ps, ElemList n)
{
    if ((*ps)->length == (*ps)->capacity)
    {
        int newcapacity = (*ps)->capacity == 0 ? 4 : (*ps)->capacity * 2;
        ElemList *temp = (ElemList *)realloc((*ps)->a, newcapacity * sizeof(ElemList));
        if (temp == NULL)
        {
            printf("分配内存失败");
            exit(-1);
        }
        (*ps)->a = temp;
        (*ps)->capacity = newcapacity;
    }

    (*ps)->a[(*ps)->length] = n;
    (*ps)->length++;
}
void GetElem(SL *ps, int i, ElemList **e)
{
    if (i < 1 || i > ps->length)
    {
        return -1;
    }
    e = ps->a[i - 1];
    return 1;
}
void SeqListPopBack(SL *ps)
{
}
void SeqListPushFront(SL *ps, ElemList n);
void SeqListPopFront(SL *ps);
void LocateElem(SL *ps, ElemList e)
{
    int i = 0;
    while (ps->length > i && ps->a[i] == e)
    {

        printf("找到了，值为%d", e);
        return;
        ++i;
    }
    printf("顺序表中没有这个值");
}