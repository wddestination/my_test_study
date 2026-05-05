#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc, char *argv[])
{
    // 请在此输入您的代码
    char ch[101];
    if (fgets(ch, sizeof(ch), stdin) != NULL)
    {
        int len = strlen(ch);
        if (len > 0 && ch[len - 1] == '\n')
        {
            ch[len - 1] = '\0';
            len--;
        }
        int left = 0;
        int right = len - 1;
        while (left < right)
        {
            char temp = ch[left];
            ch[left] = ch[right];
            ch[right] = temp;
            left++;
            right--;
        }
        printf("%s", ch);
    }
    else
    {
        return 0;
    }

    return 0;
}