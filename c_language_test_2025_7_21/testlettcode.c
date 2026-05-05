/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
 #define N 1000
int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    int i=0, k=0, u=0, temp;
    for(int j=0; j<numsSize; j++)
    {

        for(i=j; i<numsSize -1; i++)
        {
            temp = target - nums[i];
            k = i;
            if(nums[i+1] == temp)
            {
                u = i+1;
            }
            
        }
    }
    returnSize[0] = k;
    returnSize[1] = u;
}
int main()
{
    int nums[N];
    int target;
    scanf("%d", &target);
    int back[2];
    twoSum(nums, N, target, back);
    printf("[%d,%d]", back[0], back[1]);
    // back = twoSum(nums, N, target, );
    return 0;
}