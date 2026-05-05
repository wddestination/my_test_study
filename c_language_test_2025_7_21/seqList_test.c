#include<stdio.h>
#include"SeqList.h"
#include"D:\study_test\c_language_test_2025_7_21\SqeList.c"
#define  ElemType  int
// typedef struct SqeList
// #define N 10
// {
//     ElemType a[N];
//     int length; 
// }SqList;  
// void CreateList(SqList **SL, ElemType a[], int n)
// {
//     int i = 0, k = 0;
//     *SL = (SqList *)malloc(sizeof(SqList));

// }
void craeteList()
{
    SL sl;
    SeqListInit(&sl);

}
int main ()
{
    craeteList();
    return 0;
}