/*
 * 数据结构实验三：树和二叉树
 * 必做题：先序遍历并打印层号
 * 选做题1：按层次遍历二叉树
 * 选做题2：实现先序、中序、后序遍历，并求深度
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX_QUEUE_SIZE 100  // 假设树节点不超过100个

// 二叉树结点定义
typedef struct BiTNode {
    char data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;

// 队列结构（用于层次遍历）
typedef struct Queue {
    BiTree data[MAX_QUEUE_SIZE];
    int front, rear;
} Queue;

// 队列操作函数声明
void initQueue(Queue *q);
int isEmpty(Queue *q);
void enqueue(Queue *q, BiTree node);
BiTree dequeue(Queue *q);

// 二叉树操作函数声明
BiTree createBiTree(void);
void preorder(BiTree T);
void inorder(BiTree T);
void postorder(BiTree T);
void preorderWithLevel(BiTree T, int level);
int getDepth(BiTree T);
void levelOrder(BiTree T);  // 层次遍历

// 主函数
int main() {
    BiTree root = NULL;

    printf("请输入二叉树的前序扩展序列（用#表示空，如 ab##c##）：\n");
    root = createBiTree();

    if (root == NULL) {
        printf("空树！\n");
        return 0;
    }

    printf("\n=== 必做题：带层号的先序遍历 ===\n");
    preorderWithLevel(root, 0);

    printf("\n=== 选做题2：三种遍历 + 深度 ===\n");
    printf("先序遍历："); preorder(root); printf("\n");
    printf("中序遍历："); inorder(root); printf("\n");
    printf("后序遍历："); postorder(root); printf("\n");
    printf("树的深度：%d\n", getDepth(root));

    printf("\n=== 选做题1：层次遍历（从上到下，从左到右）===\n");
    levelOrder(root);
    printf("\n");

    return 0;
}

// 以前序扩展序列创建二叉树（# 表示空）
BiTree createBiTree(void) {
    char ch = getchar();
    if (ch == '#') {
        return NULL;
    } else {
        BiTree node = (BiTree)malloc(sizeof(BiTNode));
        node->data = ch;
        node->lchild = createBiTree();
        node->rchild = createBiTree();
        return node;
    }
}

// 先序遍历（不带层号）
void preorder(BiTree T) {
    if (T) {
        printf("%c ", T->data);
        preorder(T->lchild);
        preorder(T->rchild);
    }
}

// 中序遍历
void inorder(BiTree T) {
    if (T) {
        inorder(T->lchild);
        printf("%c ", T->data);
        inorder(T->rchild);
    }
}

// 后序遍历
void postorder(BiTree T) {
    if (T) {
        postorder(T->lchild);
        postorder(T->rchild);
        printf("%c ", T->data);
    }
}

// 必做题：带层号的先序遍历
void preorderWithLevel(BiTree T, int level) {
    if (T) {
        printf("[第%d层] %c\n", level, T->data);
        preorderWithLevel(T->lchild, level + 1);
        preorderWithLevel(T->rchild, level + 1);
    }
}

// 求树的深度
int getDepth(BiTree T) {
    if (!T) return 0;
    int left = getDepth(T->lchild);
    int right = getDepth(T->rchild);
    return (left > right ? left : right) + 1;
}

// 初始化队列
void initQueue(Queue *q) {
    q->front = 0;
    q->rear = 0;
}

// 判断队列是否为空
int isEmpty(Queue *q) {
    return q->front == q->rear;
}

// 入队
void enqueue(Queue *q, BiTree node) {
    if ((q->rear + 1) % MAX_QUEUE_SIZE == q->front) {
        printf("队列满！\n");
        return;
    }
    q->data[q->rear] = node;
    q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
}

// 出队
BiTree dequeue(Queue *q) {
    if (isEmpty(q)) return NULL;
    BiTree node = q->data[q->front];
    q->front = (q->front + 1) % MAX_QUEUE_SIZE;
    return node;
}

// 选做题1：层次遍历（广度优先）
void levelOrder(BiTree T) {
    if (!T) return;

    Queue q;
    initQueue(&q);
    enqueue(&q, T);

    while (!isEmpty(&q)) {
        BiTree node = dequeue(&q);
        printf("%c ", node->data);

        if (node->lchild) enqueue(&q, node->lchild);
        if (node->rchild) enqueue(&q, node->rchild);
    }
}