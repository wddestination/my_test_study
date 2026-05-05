#include<stdio.h>
typedef int Elemtype;
typedef struct List
{
    Elemtype *date;
    struct List *next;

}LinkNode;
void Commnode(LinkNode *LA, LinkNode *LB, LinkNode *LC)
{
    LinkNode *pa = LA ->next,*pb = LB ->next, *pc = LC->next, *p, *r;
    r = LA;
    while(pa != NULL)
    {
        while (pa != NULL && pa->date > pb->date)
        {
            /* code */
            pb = pb->next;
        }
        while (pa != NULL && pa->date > pc ->date)
        {
            /* code */
            pc = pc->next;
        }
        if(pa ->date == pb->date && pa->date == pc->date)
        {
            r->next = pa;
            r = pa;
            pa = pa->next;
        }
        else
        {
            p = pa;
            pa = pa->next;
            free(p);
        }
        
    }

}