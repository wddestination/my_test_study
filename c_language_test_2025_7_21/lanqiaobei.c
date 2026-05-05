// #include <stdio.h>
// #include <stdlib.h>
// #include<string.h>
// #include <ctype.h>
// int main(int argc, char *argv[])
// {
//   // 请在此输入您的代码
//   char str[101];
//   fgets(str, sizeof(str), stdin);
//   int len = strlen(str);
//   if(len > 0 && str[len - 1] == '\n')
//   {
//     str[len - 1] = '\0';
//     len--;
//   }
//   char seen[128] = {0};
//   for(int i = 0; i < len; i++)
//   {
//     char c = str[i];
//     if(c > 'A' && c < 'Z')
//     {
//       c = c - 'A' + 'a';
//     }
//     if(seen[c])
//     {
//       printf("NO\n");
//       return 0;
//     }
//     seen[c] = 1;

//   }
//   printf("YES\n");
//   return 0;
// }
// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>
// int main(int argc, char *argv[])
// {
//     // 请在此输入您的代码
//     int s1[218] = {0};
//     int s2[218] = {0};
//     char str1[101];
//     char str2[101];
//     scanf("%s", str1);
//     scanf("%s", str2);
//     int len1 = strlen(str1);
//     int len2 = strlen(str2);
//     for (int i = 0; i < len1; i++)
//     {
//         char c = str1[i];
//         if (s1[c] > 0)
//         {
//             s1[c]++;
//         }
//         s1[c] = 1;
//     }
//     for (int i = 0; i < len2; i++)
//     {
//         char c = str2[i];
//         if (s2[c] > 0)
//         {
//             s2[c]++;
//         }
//         s2[c] = 1;
//     }
//     if (memcmp(s1, s2, sizeof(s1)) == 0)
//     {
//         printf("YES\n");
//     }
//     else
//         printf("NO\n");
//     return 0;
#include <stdio.h>
#include <stdlib.h>
#include<string.h>
int main(int argc, char *argv[])
{
  // 请在此输入您的代码
  char input[501];
  scanf("%s", input);
  int len = strlen(input);
  if(len == 0)
  {
    printf("NO\n");
    return 0;
  }
  int count = 0;
  int idx = 0;
  char compress[501] = {0};
  for(int i=0; i<len;)
  {
    char c = input[i];
    
    while(i < len && c == input[i])
    {
      count++;
      i++;
    }
    compress[idx++] = c;
    if(count > 1)
    {
      char str_num[5];
      int str_len = sprintf(str_num, "%d", count);
      for(int j = 0; j < str_len; j++)
      {
        compress[idx++] = str_num[j];
      }
    }
  }
  compress[idx] = '\0';
  if(str_len(compress) < len)
  {
    printf("%s", compress);
    return 0;
  }
  else
  printf("NO\n");
  return 0;
}