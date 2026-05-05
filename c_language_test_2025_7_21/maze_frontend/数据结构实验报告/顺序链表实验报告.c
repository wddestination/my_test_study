// #include <stdio.h>
// #include <stdbool.h>
// #include <stdlib.h>

// typedef struct LinkNode
// {
//     int date;              // 链表数据
//     struct LinkNode *next; // 链表的指针域
// } LinkNode;

// void InitList(LinkNode **SL)
// {
//     (*SL) = (LinkNode *)malloc(sizeof(LinkNode));
//     (*SL)->date = -1; // 初始化头节点的 date 字段
//     (*SL)->next = NULL;
// }

// void PrintfList(LinkNode **SL)
// {
//     LinkNode *p = (*SL)->next; // 从第一个有效节点开始打印
//     while (p != NULL)
//     {
//         printf("%d ", p->date);
//         p = p->next;
//     }
//     printf("\n");
// }

// bool ListInsret(LinkNode **SL, int i, int e)
// {
//     int k = 0; // 用于记录链表中节点数量
//     LinkNode *p = *SL;
//     while (p != NULL && k < i)
//     {
//         p = p->next;
//         k++;
//     }
//     if (p == NULL || i < 0)
//     {
//         printf("没有此节点，请重新输入\n");
//         return false;
//     }
//     LinkNode *q = (LinkNode *)malloc(sizeof(LinkNode));
//     q->date = e;
//     q->next = p->next;
//     p->next = q;
//     return true;
// }

// int main()
// {
//     int arr[] = {1, 2, 3, 4, 5, 6};
//     int pos = 5;
//     int j = (sizeof(arr) / sizeof(arr[0]));
//     LinkNode *SL;
//     InitList(&SL); // 初始化链表
//     for (int i = 0; i < j; i++)
//     {
//         ListInsret(&SL, 0, arr[pos--]); // 倒序插入6， 5， 4， 3， 2， 1。
//     }
//     PrintfList(&SL);
//     return 0;
// }
#include <stdio.h>
#define Elemtype int
typedef struct LinkNode
{
    Elemtype data;
    struct LinkNode *next;
} LinkNode;
void ListInit(LinkNode **SL)
{
    (*SL) = (LinkNode *)malloc(sizeof(LinkNode));
    (*SL)->data = -1;
    (*SL)->next = NULL;
}
void PrintList(LinkNode **SL)
{
    if ((*SL)->next == NULL)
    {
        printf("该链表为空\n");
        return;
    }
    LinkNode *p = (*SL)->next;
    while (p != NULL)
    {
        printf("%d ", p->data);
        p = p->next;//注意没写这个语句会导致陷入死循环
    }
    printf("\n");
    return;
}
int LocateList(LinkNode **SL, int e)
{
    LinkNode *p = (*SL)->next;
    int pos = 0;
    while(p != NULL)
    {
        pos++;
        if(p->data == e)
        {
            return pos;
        }
        p = p->next;//没有移动指针导致陷入死循环
    }
    printf("链表没有此元素\n");
    return 0;
}
int InsretList(LinkNode **SL, int pos, int e)
{
    LinkNode *p = (*SL);
    int k = 0;
    while(p != NULL && k<pos)
    {
        p = p->next;
        k++;
    }
    if(p == NULL || k != pos)//k < pos
    {
        printf("插入位置不合适\n");
        return 0;
    }
    LinkNode *q = (LinkNode*)malloc(sizeof(LinkNode));
    q->data = e;
    q->next = p->next;
    p->next = q;
    return 0;
}