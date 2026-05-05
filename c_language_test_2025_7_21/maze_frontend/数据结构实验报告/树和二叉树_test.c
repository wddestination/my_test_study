#include<stdio.h>
#define ElemType int
#define MaxSize 100
//双亲存储结构
typedef struct BTree
{
    ElemType data;
    int parent;
}PTree[MaxSize];
//孩子链存储结构
typedef struct node
{
    ElemType data;
    struct node *son[MaxSize];
}TSonNode;
//用递归求出孩子链存储树的高度
int  TSonHeight(TSonNode *t)
{
    TSonNode *p;
    int i,h,maxh = 0;
    if(t == NULL)
    {
        return 0;
    }
    for(i=0; i<MaxSize; i++)
    {
        p = t->son[i];
        if(p != NULL)
        {
            h = TSonHeight(p);
            if(maxh < h)
            maxh = h;
        }
    }
    return (maxh + 1);
}
