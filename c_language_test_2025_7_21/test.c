#include <stdio.h>
#include <stdlib.h>
typedef int Elemtype;
typedef struct Node
{
    /* data */
    struct Node *next;
    Elemtype date;
} Node;

Node *FindElem1(Node *SL, int x)
{
    Node *L = SL->next;
    while (L->next != NULL)
    {
        if (L->date == x)
        {
            return L;
        }
        else
        {
            L = L->next;
        }
    }
    return NULL;
}
Node *FindElem2(Node *SL, int x)
{
    Node *p = SL->next;
    while (p->next != NULL)
    {
        if (p->date != x && p->date < x)
        {
            p = p->next;
        }
        else if (p->next == x)
        {
            return p;
        }
        else if (p->next > x)
        {
            return NULL;
        }
    }
}
// 另类的头插法,将单链表中的元素进行逆转,这是人写的出的嘛?
void ReserveList(Node *SL)
{
    Node *p = SL->next;
    Node *q = NULL;
    SL->next = NULL;
    while (p->next != NULL)
    {
        q = p->next;
        p->next = SL->next;
        SL->next = p;
        p = q;
    }
}
// 快慢指针法，测试单链表中间元素值
Elemtype FindMiddle(Node *SL)
{
    Node *p = SL->next;
    Node *fast = SL->next;
    Node *slow = SL->next; // 快指针是慢指针跳动速度的二倍，因此在快指针到达单链表的末尾时候，慢指针指向的就是中间元素
    while (fast->next != NULL)
    {
        fast = fast->next->next;
        slow = slow->next;
    }
    return slow->date;
}
void inserBeforFirstMax(Node *L, Elemtype x)
{
    Node *p = L->next;
    Node *preMax = L->next;
    Node *pre = L->next;
    Elemtype Max = p->date;
    // 查找最大值，并用指针preMax指向第一个最大值位置
    while (p->next != NULL)
    {
        if (p->date > Max)
        {
            Max = p->date;
            preMax = pre;
        }
        pre = p;
        p = p->next;
    }
    // 找到了第一个最大值的位置后进行插入元素
    Node *q = (Node *)malloc(sizeof(Node));
    q->date = x;
    q->next = preMax->next;
    preMax->next = q;
}
void PrintfAndList(Node *SL)
{
    if (SL->next == NULL || SL == NULL)
        return;
    Node *p = SL->next;
    SL->next = NULL;
    Node *q = NULL;
    // 将链表里面的次序倒转
    while (p != NULL)
    {
        q = p->next;
        p->next = SL->next;
        SL->next = p;
        p = q;
    }
    // 进行打印倒转后链表，并将链表空间释放
    p = SL->next;
    while (p != NULL)
    {
        q = p->next;
        printf("%d ", p->date);
        free(p);
        p = q;
    }
    SL->next = NULL; // 将头节点的next指针置为NULL
}
typedef struct DNode
{
    Elemtype date;
    struct DNode *prior;
    struct DNode *next;
    Elemtype freq;
} DNode;
int LocateNode(DNode *SL, int x)
{
    if (SL == NULL || SL->next == NULL)
    {
        return 0; // 空链表中没有节点
    }
    DNode *p = SL->next;
    while (p != NULL && p->date != x)
    {
        p = p->next;
    }
    // 未找到x
    if (p == NULL)
    {
        return 0;
    }
    p->freq++;
    DNode *q = p->prior;
    while (q->freq < p->freq && p != SL)
    {
        p->prior->next = p->next;
        if (p->next != NULL)
            p->next->prior = p->prior;
        q->prior->next = p;
        p->prior = q->prior;
        p->next = q;
        q->prior = p;
        q = p->prior;
    }
    return 1;
}
typedef struct Sqstack
{
    char date[100];
    int top;
} Sqstack;
void InintSqstack(Sqstack *s)
{
    s = (Sqstack *)malloc(sizeof(Sqstack));
    (s)->top = -1;
}
// 计算器的'+','-','*','/'运算
void trans(char *exp, char postexp[])
{
    char e;
    Sqstack *Optr;
    InintSqstack(Optr);
    int i = 0;
    while (*exp != '\0')
    {
        switch (*exp)
        {
        case '(': // 判断是否为'('
            push(Optr, e);
            exp++;
            break;
        case ')':
            pop(Optr, e);
            while (e != '(')
            {
                postexp[i++] = e;
                pop(Optr, e);
            }
            exp++;
            break;
        case '+':
        case '-':
            while (!StackEmpty(Optr))
            {
                GetTop(Optr, e);
                if (e != '(')
                {
                    pop(Optr, e);
                    postexp[i++] = e;
                }
                else
                    break;
            }
            push(Optr, e); //?
            exp++;
            break;
        case '*':
        case '/':
            while (!StackEmpty(Optr))
            {
                GetTop(Optr, e);
                if (e == '*' || e == '/')
                {
                    pop(Optr, e);
                    postexp[i++] = e;
                }
                else
                    break;
            }
            push(Optr, *exp);
            exp++;
            break;
        default:
            while (*exp <= '9' && *exp >= '0')
            {
                postexp[i++] = *exp++;
            }
            postexp[i++] = '#';
        }
        while (!StackEmpty(Optr))
        {
            pop(Optr, e);
            postexp[i++] = e;
        }
        postexp[i] = '\0';
        DestroyStack(Optr);
    }
}
// 用栈走迷宫
typedef struct test
{
    /* data */
    int i, j;
    int di; // 用来记录下一个相邻可走的方块位'0'为向上走，然后依次顺时针增加到3
} Box;
#define MaxSize 1000
#include <stdbool.h>
typedef struct test
{
    /* data */
    Box date[MaxSize];
    int top;
} SqType;
#define C 8
#define L 8
bool mgpath(int xi, int yi, int xe, int ye)
{
    int mg[L + 2][C + 2];
    Box path[MaxSize], e;
    int i, j, i1, j1, k;
    int di;
    bool find;
    SqType *st;
    InintSqstack(st);
    e.i = xi, e.j = yi, e.di = -1;
    Push(st, e);
    mg[xi][yi] = -1;
    while (!StackEmpty(st))
    {
        GetTop(st, e);
        i = e.i, j = e.j, di = e.di;
        if (e.i == xe && e.j == ye)
        {
            k = 0;
            Pop(st, e);
            path[k++] = e;
            while (k > 0)
            {
                printf("(%d,%d)", path[k - 1].i, path[k - 1].j);
                if ((k - 1) % 5 == 0)
                {
                    printf("\n");
                }
                k--;
            }
            DestroyStack(st);
        }
        find = false;
        while (di < 4 && !find)
        {
            di++;
            switch (di)
            {
            case 0:
                i1 = i - 1, j1 = j;
                break;
            case 1:
                i1 = i, j1 = j + 1;
                break;
            case 2:
                i1 = i + 1, j1 = j;
                break;
            case 3:
                i1 = i, j1 = j - 1;
                break;
            }
            if (mg[i1][j1] == 0)
            {
                find = true;
                break;
            }
        }
        if(find)
        {
            mg[i][j] = -1;
            st->date[st->top].di = di;
            e.i = i1, e.j = j1, e.di = -1;
            Push(st, e);
        }
        else
        {
            Pop(st, e);
            mg[e.i][e.j] = 0;
        }

    }
    