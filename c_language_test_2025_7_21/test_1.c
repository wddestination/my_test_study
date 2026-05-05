#include<stdio.h>
typedef struct LNode {
    int data;           // 数据域
    struct LNode *next; // 指针域
} LNode, *LinkList;     // 单链表节点类型
// 创建单链表（头插法）
void CreateList_Head(LinkList *L, int arr[], int n) {
    *L = (LinkList)malloc(sizeof(LNode));  // 创建头节点
    (*L)->next = NULL;
    
    for (int i = n - 1; i >= 0; i--) {
        LNode *s = (LNode*)malloc(sizeof(LNode));
        s->data = arr[i];
        s->next = (*L)->next;
        (*L)->next = s;
    }
}

// 输出单链表内容
void PrintLinkList(LinkList L) {
    LNode *p = L->next;  // 跳过头节点
    printf("单链表内容：");
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
}

// 查找元素位置（首位置为1）
int LocateElem_Link(LinkList L, int e) {
    LNode *p = L->next;
    int pos = 1;
    while (p != NULL) {
        if (p->data == e) {
            return pos;
        }
        p = p->next;
        pos++;
    }
    return 0;  // 未找到返回0
}

// 在指定位置插入元素
int InsertList_Link(LinkList L, int pos, int e) {
    LNode *p = L;
    int j = 0;
    
    // 找到第pos-1个节点
    while (p != NULL && j < pos - 1) {
        p = p->next;
        j++;
    }
    
    if (p == NULL || j > pos - 1) {
        printf("插入位置不合理！\n");
        return 0;
    }
    
    LNode *s = (LNode*)malloc(sizeof(LNode));
    s->data = e;
    s->next = p->next;
    p->next = s;
    return 1;
}

// 删除指定元素
int DeleteList_Link(LinkList L, int e) {
    LNode *p = L;
    while (p->next != NULL) {
        if (p->next->data == e) {
            LNode *q = p->next;
            p->next = q->next;
            free(q);
            return 1;
        }
        p = p->next;
    }
    printf("元素%d不在单链表中！\n", e);
    return 0;
}

// 翻转单链表
void ReverseList_Link(LinkList L) {
    if (L->next == NULL || L->next->next == NULL) return;
    
    LNode *prev = NULL;
    LNode *curr = L->next;
    LNode *next = NULL;
    
    while (curr != NULL) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    
    L->next = prev;
}
int main() {
    LinkList L;
    int arr[] = {1, 2, 3, 4, 5, 6};
    int n = 6;
    
    // 创建单链表
    CreateList_Head(&L, arr, n);
    
    // 输出单链表
    PrintLinkList(L);
    
    // 查找元素
    int search_num;
    printf("请输入要查找的整数：");
    scanf("%d", &search_num);
    int pos = LocateElem_Link(L, search_num);
    if (pos) {
        printf("元素%d在单链表中的位置：%d\n", search_num, pos);
    } else {
        printf("元素%d不在单链表中\n", search_num);
    }
    
    // 插入元素
    int insert_num, insert_pos;
    printf("请输入要插入的整数和位置：");
    scanf("%d %d", &insert_num, &insert_pos);
    if (InsertList_Link(L, insert_pos, insert_num)) {
        printf("插入成功！");
        PrintLinkList(L);
    }
    
    // 删除元素
    int delete_num;
    printf("请输入要删除的整数：");
    scanf("%d", &delete_num);
    if (DeleteList_Link(L, delete_num)) {
        printf("删除成功！");
        PrintLinkList(L);
    }
    
    // 翻转单链表
    printf("翻转单链表：");
    ReverseList_Link(L);
    PrintLinkList(L);
    
    return 0;
}