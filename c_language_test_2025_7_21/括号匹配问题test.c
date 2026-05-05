#include<stdio.h>
#include<string.h>
#include<stdbool.h>
#define MAXSIZE 100
typedef struct Sqstack
{
    char data[MAXSIZE];
    int top;
}Sqstack;
bool ismatch(Sqstack *s, char arr[])
{
    s = (Sqstack *)malloc(sizeof(Sqstack));
    int length = strlen(arr);
    char e;
    if(arr[0] == '\0')
    {
        return -1;
    }
    for(int i=0; i<length; i++)
    {
        if(arr[i] != ')' || arr[i] != '}' || arr[i] != ']')
        {
            push(s, arr[i]);
        }
        while(!StackEmpty(s))
        {
            pop(s,&e);
            if(arr[i] == ')' && e == '(')
            {
                break;
            }
            else if(arr[i] == '}' && e == '{')
            break;
            else if(arr[i] == ']' && e == '[')
            break;
        }
        return false;
    }
    
}
