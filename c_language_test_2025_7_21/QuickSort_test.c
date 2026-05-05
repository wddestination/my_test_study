void QuickSort(int R[], int s, int t)
{
    if (s >= t)
    {
        return; // empty or single element range
    }

    int left = s;
    int right = t;
    int pivot = R[left];

    while (left < right)
    {
        while (left < right && R[right] >= pivot)
        {
            right--;
        }
        if (left < right)
        {
            R[left] = R[right];
            left++;
        }

        while (left < right && R[left] <= pivot)
        {
            left++;
        }
        if (left < right)
        {
            R[right] = R[left];
            right--;
        }
    }

    R[left] = pivot; // pivot goes to the meeting point

    QuickSort(R, s, left - 1);
    QuickSort(R, left + 1, t);
}