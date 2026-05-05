#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#define ElemType int
#define MaxSize 100
typedef struct SqQueue
{
    /* data */
    ElemType date[MaxSize];
    int front;
    int rear;
} SqQueue;
void InitQueue(SqQueue **q)
{
    (*q) = (SqQueue *)malloc(sizeof(SqQueue));
    (*q)->front = (*q)->rear = -1;
}
void DestroyQueue(SqQueue **q)
{
    free((*q));
}
bool QueueEmpty(SqQueue **q)
{
    return ((*q)->front == (*q)->rear);
}
bool enQueue(SqQueue *q, ElemType e)
{
    if (q->rear == MaxSize - 1)
    {
        return false;
    }
    q->rear++;
    q->date[q->rear] = e;
    return true;
}
bool deQueue(SqQueue *q, ElemType *e)
{
    if (q->front == q->rear)
        return false;
    q->front--;
    (*e) = q->date[q->front];
    return true;
}
// 循环队列
void InitQueue(SqQueue *q)
{
    q = (SqQueue *)malloc(sizeof(SqQueue));
    q->front = q->rear = 0;
}
void DestroyQueue(SqQueue *q)
{
    free(q);
}
bool enQueue(SqQueue *q, ElemType e)
{
    if (q->rear + 1 % MaxSize == q->front)
        return false;
    q->rear = q->rear + 1 % MaxSize;
    q->date[q->rear] = e;
    return true;
}
bool deQueue(SqQueue *q, ElemType *e)
{
    if (q->front == q->rear)
        return false;
    q->front = q->front + 1 % MaxSize;
    e = q->date[q->front];
}
// 链队
typedef struct qnode
{
    ElemType date;
    struct qnode *next;
} DateNode;
typedef struct HeadNode
{
    DateNode *front;
    DateNode *rear;
} HeadNode;
void InitListQu(HeadNode *q)
{
    q->front = q->rear = NULL;
}
bool DestroyListQu(HeadNode *q)
{
    if (q->rear == NULL)
    {
        free(q);
        return false;
    }
    DateNode *p, *pre;
    pre = q->front;
    p = pre->next;
    while (p != NULL)
    {
        free(pre);
        pre = p;
        p = p->next;
    }
    free(pre);
    free(q);
    return true;
}
bool enListQu(HeadNode *q, ElemType e)
{
    DateNode * p  = (DateNode *)malloc(sizeof(DateNode));
    p->date = e;
    q->rear->next = p;
    q->rear = p;
    p->next = NULL;
    return true;
}
bool deListQu(HeadNode *q, ElemType *e)
{
    if(q->rear == NULL)
    return false;
    DateNode * p = q->front;
    if(p->next == NULL)
    {
        q->front = q->rear = NULL;
    }
    e = p->date;
    q->front = p->next;
    free(p);
    return true;
}


