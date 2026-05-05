void SelectSort(int R[], int n)
{
    int k;
    int i,j;
    for(i=0; i<n - 1; i++)
    {
        k =  i;
        for(j = i + 1; j< n; j++)
        {
            if(R[j] < R[k])
            {
                k = j;
            }

        }
        if(k != i)
        {
            int temp = R[k];
            R[k] = R[i];
            R[i] = temp;
        }
    }
}