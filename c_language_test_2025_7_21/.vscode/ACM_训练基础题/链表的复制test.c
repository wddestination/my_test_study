#include <stdio.h>
#include <stdlib.h>

// 定义复杂链表节点结构
struct ComplexListNode
{
    int val;
    struct ComplexListNode *next;
    struct ComplexListNode *random;
};

// 复制复杂链表的函数
struct ComplexListNode *copyComplexList(struct ComplexListNode *head)
{
    if (head == NULL)
    {
        return NULL; // 链表为空，直接返回
    }

    // 第一步：复制节点并插入到原链表中
    struct ComplexListNode *curr = head;
    while (curr)
    {
        struct ComplexListNode *newNode = (struct ComplexListNode *)malloc(sizeof(struct ComplexListNode));
        newNode->val = curr->val;
        newNode->next = curr->next;
        newNode->random = NULL; // 暂时不设置 random
        curr->next = newNode;
        curr = newNode->next;
    }

    // 第二步：设置新节点的 random 指针
    curr = head;
    while (curr)
    {
        if (curr->random)
        {
            curr->next->random = curr->random->next;
        }
        curr = curr->next->next; // 跳过新节点
    }

    // 第三步：拆分链表
    struct ComplexListNode *newHead = head->next;
    curr = head;
    while (curr)
    {
        struct ComplexListNode *newNode = curr->next;
        curr->next = newNode->next;
        if (newNode->next)
        {
            newNode->next = newNode->next->next;
        }
        curr = curr->next;
    }

    return newHead;
}

// 辅助函数：创建复杂链表
struct ComplexListNode *createComplexList(int *values, int size, int *randomIndices)
{
    if (size == 0)
    {
        return NULL;
    }

    struct ComplexListNode **nodes = (struct ComplexListNode **)malloc(size * sizeof(struct ComplexListNode *));
    for (int i = 0; i < size; i++)
    {
        nodes[i] = (struct ComplexListNode *)malloc(sizeof(struct ComplexListNode));
        nodes[i]->val = values[i];
        nodes[i]->next = NULL;
        nodes[i]->random = NULL;
    }

    for (int i = 0; i < size - 1; i++)
    {
        nodes[i]->next = nodes[i + 1];
    }

    for (int i = 0; i < size; i++)
    {
        if (randomIndices[i] != -1)
        {
            nodes[i]->random = nodes[randomIndices[i]];
        }
    }

    struct ComplexListNode *head = nodes[0];
    free(nodes);
    return head;
}

// 辅助函数：打印复杂链表
void printComplexList(struct ComplexListNode *head)
{
    struct ComplexListNode *curr = head;
    while (curr)
    {
        printf("Node val: %d, Random val: %d\n", curr->val, curr->random ? curr->random->val : -1);
        curr = curr->next;
    }
}

// 主函数
int main()
{
    int values[] = {1, 2, 3, 4, 5};
    int randomIndices[] = {2, 4, -1, 0, 1}; // -1 表示 random 为 NULL
    int size = sizeof(values) / sizeof(values[0]);

    struct ComplexListNode *list = createComplexList(values, size, randomIndices);
    printf("原链表:\n");
    printComplexList(list);

    struct ComplexListNode *copiedList = copyComplexList(list);
    printf("\n复制后的链表:\n");
    printComplexList(copiedList);

    return 0;
}