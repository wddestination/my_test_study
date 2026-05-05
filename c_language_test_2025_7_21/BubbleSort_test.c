typedef int RecType;
#include<stdbool.h>
void BubbleSort(RecType R[], int n)
{
    int i,j;
    int temp;
    bool flag;
    for(i=0; i<n-1; i++)
    {
        flag = false;
        for(j=0; j<n-i-1; j++)
        {

            if(R[j] > R[j+1])
            {
                temp = R[j];
                R[j] = R[j+1];
                R[j+1] = temp;
                flag = true;
            }
        }
        if(!flag)
        return;
    }
    return;
}