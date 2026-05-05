#include <stdio.h>
#include <stdlib.h>

// 定义链表节点结构
typedef struct ListNode
{
    int data;
    struct ListNode *next;
} ListNode;

// 检查链表是否有环
int hasCycle(ListNode *head)
{
    if (head == NULL || head->next == NULL)
    {
        return 0; // 空链表或只有一个节点的链表不可能有环
    }

    ListNode *slow = head; // 慢指针
    ListNode *fast = head; // 快指针

    while (fast != NULL && fast->next != NULL)
    {
        slow = slow->next;       // 慢指针每次走一步
        fast = fast->next->next; // 快指针每次走两步

        if (slow == fast)
        {
            return 1; // 快慢指针相遇，说明链表有环
        }
    }

    return 0; // 快指针到达链表末尾，说明链表无环
}

// 创建新节点
ListNode *createNode(int data)
{
    ListNode *newNode = (ListNode *)malloc(sizeof(ListNode));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// 测试代码
int main()
{
    // 创建链表 1 -> 2 -> 3 -> 4 -> 5 -> NULL
    ListNode *head = createNode(1);
    head->next = createNode(2);
    head->next->next = createNode(3);
    head->next->next->next = createNode(4);
    head->next->next->next->next = createNode(5);

    // 检查链表是否有环
    if (hasCycle(head))
    {
        printf("链表有环\n");
    }
    else
    {
        printf("链表无环\n");
    }

    // 创建一个有环的链表 1 -> 2 -> 3 -> 4 -> 5 -> 3 (环)
    head->next->next->next->next->next = head->next->next;

    // 再次检查链表是否有环
    if (hasCycle(head))
    {
        printf("链表有环\n");
    }
    else
    {
        printf("链表无环\n");
    }

    return 0;
}