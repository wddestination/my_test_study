#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MaxLen 100
#define MaxSize 100

// ================== 第一部分：回文判断（中心对称字符串） ==================
typedef struct node {
    char data;
    struct node *next;
} cnode;

cnode* create(char s[]) {
    int i = 0;
    cnode *h = NULL, *p, *r = NULL;
    while (s[i] != '\0') {
        p = (cnode*)malloc(sizeof(cnode));
        p->data = s[i];
        p->next = NULL;
        if (i == 0) {
            h = p;
            r = p;
        } else {
            r->next = p;
            r = p;
        }
        i++;
    }
    return h;
}

int judge(cnode* h) {
    char st[MaxLen];
    int top = 0;
    cnode* p = h;
    while (p != NULL) {
        st[top++] = p->data;
        p = p->next;
    }
    p = h;
    while (p != NULL) {
        if (p->data != st[--top]) {
            return 0;
        }
        p = p->next;
    }
    return 1;
}

void test_palindrome() {
    char str[MaxLen];
    printf("\n>>> 功能1：判断字符串是否为中心对称（回文）\n");
    printf("请输入一个字符串: ");
    scanf("%s", str);
    cnode* h = create(str);
    if (judge(h) == 1)
        printf("【结果】\"%s\" 是中心对称字符串。\n", str);
    else
        printf("【结果】\"%s\" 不是中心对称字符串。\n", str);
}

// ================== 第二部分：环形队列（使用全局变量修复传值问题） ==================
#define QUEUE_MAX 6
char qu[QUEUE_MAX];      // 全局队列数组
int rear = -1;           // 初始为 -1，表示空
int len = 0;

int enqueue(char x) {
    if (len == QUEUE_MAX) {
        printf("【警告】队列已满，无法入队 '%c'！\n", x);
        return 0;
    }
    rear = (rear + 1) % QUEUE_MAX;
    qu[rear] = x;
    len++;
    return 1;
}

int dequeue(char* x) {
    if (len == 0) {
        printf("【警告】队列为空，无法出队！\n");
        return 0;
    }
    int front = (rear - len + 1 + QUEUE_MAX) % QUEUE_MAX;
    *x = qu[front];
    len--;
    return 1;
}

void test_circular_queue() {
    char x;
    // 重置队列状态
    rear = -1;
    len = 0;

    printf("\n>>> 功能2：环形队列操作演示（容量=%d）\n", QUEUE_MAX);
    printf("执行：a入队\n"); enqueue('a');
    printf("执行：b入队\n"); enqueue('b');
    printf("执行：c入队\n"); enqueue('c');
    printf("执行：出队一次 → ");
    if (dequeue(&x)) printf("%c\n", x);

    printf("执行：d入队\n"); enqueue('d');
    printf("执行：e入队\n"); enqueue('e');
    printf("执行：出队一次 → ");
    if (dequeue(&x)) printf("%c\n", x);

    printf("执行：f入队\n"); enqueue('f');
    printf("执行：g入队 → ");
    if (!enqueue('g')) printf("(失败，队列已满)\n");

    printf("执行：出队一次 → ");
    if (dequeue(&x)) printf("%c\n", x);

    printf("余下元素依次出队：");
    while (len > 0) {
        dequeue(&x);
        printf("%c ", x);
    }
    printf("\n【队列演示结束】\n");
}

// ================== 第三部分：括号匹配检测 ==================
int isMatch(char* expr) {
    char stack[MaxSize];
    int top = -1;
    for (int i = 0; expr[i] != '\0'; i++) {
        char ch = expr[i];
        if (ch == '(' || ch == '[' || ch == '{') {
            stack[++top] = ch;
        } else if (ch == ')' || ch == ']' || ch == '}') {
            if (top == -1) return 0;
            char t = stack[top--];
            if ((ch == ')' && t != '(') ||
                (ch == ']' && t != '[') ||
                (ch == '}' && t != '{'))
                return 0;
        }
    }
    return (top == -1);
}

void test_bracket_match() {
    char expr[MaxSize];
    printf("\n>>> 功能3：检测表达式中圆括号、方括号、花括号是否匹配\n");
    printf("请输入表达式（可含其他字符）: ");
    scanf("%s", expr);  // 简化输入，不支持空格
    if (isMatch(expr))
        printf("【结果】括号匹配正确！✅\n");
    else
        printf("【结果】括号不匹配！❌\n");
}

// ================== 主菜单 ==================
int main() {
    int choice;
    while (1) {
        printf("\n========== 栈与队列综合实验 ==========\n");
        printf("1. 测试中心对称字符串（回文）\n");
        printf("2. 演示环形队列操作\n");
        printf("3. 检测括号是否匹配\n");
        printf("0. 退出程序\n");
        printf("请选择功能 (0-3): ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: test_palindrome(); break;
            case 2: test_circular_queue(); break;
            case 3: test_bracket_match(); break;
            case 0:
                printf("感谢使用！再见！\n");
                return 0;
            default:
                printf("无效选项，请重新输入！\n");
        }
        printf("\n按回车继续...");
        while (getchar() != '\n'); // 清空输入缓冲
        getchar();
    }
}