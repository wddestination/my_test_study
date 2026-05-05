// #include <stdio.h>
// #define MAXSIZE 100 // 定义顺序表的最大长度
// typedef struct
// {
//     int data[MAXSIZE]; // 存储顺序表元素的数组
//     int length;        // 顺序表的当前长度
// } SeqList;             // 顺序表类型定义
// // 初始化顺序表
// void InitList(SeqList *L)
// {
//     L->length = 0; // 初始长度为0
// }

// // 创建顺序表并插入初始数据
// void CreateList(SeqList *L, int arr[], int n)
// {
//     if (n > MAXSIZE)
//     {
//         printf("数据量超过顺序表最大容量！\n");
//         return;
//     }
//     for (int i = 0; i < n; i++)
//     {
//         L->data[i] = arr[i];
//     }
//     L->length = n;
// }

// // 输出顺序表内容
// void PrintList(SeqList L)
// {
//     printf("顺序表内容：");
//     for (int i = 0; i < L.length; i++)
//     {
//         printf("%d ", L.data[i]);
//     }
//     printf("\n");
// }

// // 查找元素位置（首位置为1）
// int LocateElem(SeqList L, int e)
// {
//     for (int i = 0; i < L.length; i++)
//     {
//         if (L.data[i] == e)
//         {
//             return i + 1; // 返回位置（从1开始）
//         }
//     }
//     return 0; // 未找到返回0
// }

// // 在指定位置插入元素
// int InsertList(SeqList *L, int pos, int e)
// {
//     if (pos < 1 || pos > L->length + 1)
//     {
//         printf("插入位置不合理！\n");
//         return 0;
//     }
//     if (L->length >= MAXSIZE)
//     {
//         printf("顺序表已满！\n");
//         return 0;
//     }
//     for (int i = L->length - 1; i >= pos - 1; i--)
//     {
//         L->data[i + 1] = L->data[i]; // 后移元素
//     }
//     L->data[pos - 1] = e; // 插入新元素
//     L->length++;
//     return 1;
// }

// // 删除指定元素
// int DeleteList(SeqList *L, int e)
// {
//     int pos = LocateElem(*L, e);
//     if (pos == 0)
//     {
//         printf("元素%d不在顺序表中！\n", e);
//         return 0;
//     }
//     for (int i = pos - 1; i < L->length - 1; i++)
//     {
//         L->data[i] = L->data[i + 1]; // 前移元素
//     }
//     L->length--;
//     return 1;
// }

// // 翻转顺序表
// void ReverseList(SeqList *L)
// {
//     int temp;
//     for (int i = 0; i < L->length / 2; i++)
//     {
//         temp = L->data[i];
//         L->data[i] = L->data[L->length - 1 - i];
//         L->data[L->length - 1 - i] = temp;
//     }
// }
// int main()
// {
//     SeqList L;
//     int arr[] = {1, 2, 3, 4, 5, 6};
//     int n = 6;

//     // 初始化并创建顺序表
//     InitList(&L);
//     CreateList(&L, arr, n);

//     // 输出顺序表
//     PrintList(L);

//     // 查找元素
//     int search_num;
//     printf("请输入要查找的整数：");
//     scanf("%d", &search_num);
//     int pos = LocateElem(L, search_num);
//     if (pos)
//     {
//         printf("元素%d在顺序表中的位置：%d\n", search_num, pos);
//     }
//     else
//     {
//         printf("元素%d不在顺序表中\n", search_num);
//     }

//     // 插入元素
//     int insert_num, insert_pos;
//     printf("请输入要插入的整数和位置：");
//     scanf("%d %d", &insert_num, &insert_pos);
//     if (InsertList(&L, insert_pos, insert_num))
//     {
//         printf("插入成功！");
//         PrintList(L);
//     }

//     // 删除元素
//     int delete_num;
//     printf("请输入要删除的整数：");
//     scanf("%d", &delete_num);
//     if (DeleteList(&L, delete_num))
//     {
//         printf("删除成功！");
//         PrintList(L);
//     }

//     // 翻转顺序表
//     printf("翻转顺序表：");
//     ReverseList(&L);
//     PrintList(L);

//     return 0;
// }
#define MAXSIZE 100
typedef struct 
{
    int data[MAXSIZE];
    int length;
}SeqList;
void InitList(SeqList *SL)//顺序表初始化
{
    SL->length = 0;
}
void CreateList(SeqList *SL, int *arr, int n)//创建顺序表并插入初始数据
{
    if(n > MAXSIZE)
    {
        printf("插入元素大于顺序表空间");
        return;
    }
    for(int i=0; i<n; i++)
    {
        SL->data[i] = arr[i];
    }
    SL->length = n;
}
void PrintfList(SeqList SL)
{
    for(int i=0; i<SL.length; i++)
    {
        printf("%d ", SL.data[i]);
    }
    printf("\n");
}
int LocatElem(SeqList *SL, int e)
{
    for(int i=0; i<SL->length; i++)
    {
        if(SL->data[i] == e)
        {
            return i+1;
        }
    }
    printf("顺序表中没有这个数字\n");
    return 0;
}
int  InsertList(SeqList *SL, int e, int i)
{
    if(i < 0 || i> SL->length)
    {
        printf("插入的位置不合理\n");
        return 0;
    }
    if(SL->length >= MAXSIZE)
    {
        printf("顺序表中空间已满\n");
        return 0;
    }
    for(int j=SL->length-1; j>i-1; j++)
    {
        SL->data[j+1] = SL->data[j];
    }
    SL->data[i-1] = e;
    SL->length++;
    PrintfList((*SL));
    return 1;
}
void DelectList(SeqList *SL, int e)
{
    int pos;
    pos = LocatElem(SL,e);
    for(int j=pos-1; j<SL->length-1; j++)
    {
        SL->data[j] = SL->data[j+1];
    }
    SL->length--;
    printf("没找到该元素\n");
    return ;
}
void ReserveList(SeqList *SL)
{
    int temp;
    for(int i=0; i<SL->length / 2; i++)
    {
        temp = SL->data[i];
        SL->data[i] = SL->data[SL->length-1-i];
    }
    PrintfList((*SL));
    return ;
}
int main()
{
    int arr[] = {1, 2, 3, 4, 5, 6};
    SeqList SL;
    InitList(&SL);
    return 0;
}