#include<stdio.h>
#include<stdlib.h>
typedef int Elemtype;
typedef struct List
{
    Elemtype *date;
    int length;
}List;
void CreactList(Elemtype *a, List **L, int n)
{
    (*L) = (List*)malloc(sizeof(List));
    int i=0, k=0;
    while (i<n)
    {
        /* code */
        (*L)->date[k++] = a[i++];
        
    }
    (*L)->length = k;
    
}
typedef struct Listnode
{
    Elemtype date;
    struct Listnode *next;
}ListNode;
ListNode* CreatListNode(Elemtype a)
{
    ListNode *head = (ListNode*)malloc(sizeof(ListNode));
    head->next = NULL;
    ListNode *A = (ListNode*)malloc(sizeof(ListNode));
    A = head->next;
    
}

