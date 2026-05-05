
// #include <stdio.h>
// #include <string.h>
// #include <stdlib.h>

// // 构建 next 数组，next[j] 表示模式串 pattern[0..j-1] 的最长相等前后缀长度
// // next[0] = -1 表示没有前缀
// void getNext(const char *pattern, int *next)
// {
//     int j = 0, k = -1;
//     int m = strlen(pattern);
//     next[0] = -1; // next[0] 固定为 -1，表示无前缀
//     // j: 当前next数组要填的位置，k: 前缀末尾的下标
//     while (j < m - 1)
//     {
//         // k == -1 表示回溯到头，或当前字符匹配
//         // pattern[j] == pattern[k]，说明前缀和后缀可以继续扩展
//         if (k == -1 || pattern[j] == pattern[k])
//         {
//             j++;
//             k++;
//             next[j] = k; // 记录前缀长度
//         }
//         else
//         {
//             // 失配时，回溯到 next[k]，寻找更短的前缀
//             k = next[k];
//         }
//     }
// }

// // KMP 主算法，返回第一次匹配的位置
// int KMP(const char *text, const char *pattern)
// {
//     int n = strlen(text);
//     int m = strlen(pattern);
//     int i = 0, j = 0;
//     // C89/VC不支持变长数组，需动态分配
//     int *next = (int *)malloc(sizeof(int) * (m + 1));
//     getNext(pattern, next);
//     // i: 主串下标，j: 模式串下标
//     while (i < n && j < m)
//     {
//         // j == -1 说明模式串回溯到头，或者当前字符匹配
//         // 匹配时 i++, j++，否则 j 跳到 next[j]
//         if (j == -1 || text[i] == pattern[j])
//         {
//             i++;
//             j++;
//         }
//         else
//         {
//             // 利用 next 数组跳过不必要的比较
//             j = next[j];
//         }
//     }
//     free(next);
//     if (j == m)
//         return i - m; // 匹配成功，返回起始下标
//     else
//         return -1; // 未找到
// }

// // 示例用法
// int main()
// {
//     char text[] = "ababcabcacbab";
//     char pattern[] = "abcac";
//     int pos = KMP(text, pattern);
//     if (pos != -1)
//         printf("匹配成功，位置：%d\n", pos);
//     else
//         printf("未找到匹配\n");
//     return 0;
// }
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
void Getnext(const char *pattern, char *next)
{
    int n = strlen(pattern);
    int k = -1, j = 0;
    next[0] = -1;
    while (j < n - 1)
    {
        if (k == -1 || pattern[k] == pattern[j])
        {
            j++;
            k++;
            next[j] = k;
        }
        else
        {
            k = next[k];
        }
    }
}
int KMP(const char *pattern, const int *text)
{
    int i = 0, j = 0;
    int m = strlen(pattern);
    int n = strlen(text);
    int *next = (int *)malloc(sizeof(int) * (m + 1));
    Getnext(pattern, next);
    while(i<m)
    {
        if(j == -1 || text[i] == pattern[j])
        {
            i++;
            j++;

        }
        else{
            j = next[j];
        }
    }
    free(next);
    if(j == m)
    {
        return i-m;
    }
    else
    return -1; 
}