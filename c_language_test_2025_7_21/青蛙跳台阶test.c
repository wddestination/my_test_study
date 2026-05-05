#include<stdio.h>
int Jump(int stairs)
{
    if(stairs == 1)
    return 1;
    else if(stairs == 2)
    return 2;
    else
    return Jump(stairs - 1) + Jump(stairs - 2);
}
int  main()
{
    int n;
    scanf("%d", &n);
    int ret = Jump(n);
    printf("青蛙跳%d台阶有%d种跳法\n", n, ret);
    return 0;

}