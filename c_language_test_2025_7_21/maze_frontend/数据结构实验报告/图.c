#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ====================== 图的邻接表存储结构 ======================
#define MAX_VERTEX_NUM 20 // 最大顶点数

// 边表结点
typedef struct ArcNode
{
    int adjvex;              // 邻接点编号
    int weight;              // 边权值（用于带权图）
    struct ArcNode *nextarc; // 指向下一条边的指针
} ArcNode;

// 顶点表结点
typedef struct VNode
{
    int vertex;        // 顶点编号
    ArcNode *firstarc; // 指向第一条依附该顶点的边
} VNode, AdjList[MAX_VERTEX_NUM];

// 图结构
typedef struct
{
    AdjList vertices; // 邻接表
    int vexnum;       // 顶点数
    int arcnum;       // 边数
    int is_directed;  // 是否为有向图
} ALGraph;

// 队列结构（用于广度优先遍历）
typedef struct QueueNode
{
    int data;
    struct QueueNode *next;
} QueueNode;

typedef struct
{
    QueueNode *front;
    QueueNode *rear;
} Queue;

// 简单的输入缓冲区清理与停顿
static void clearInputBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        // discard
    }
}

static void waitForEnter(const char *prompt)
{
    printf("%s", prompt);
    clearInputBuffer();
    getchar();
}

// ====================== 队列操作函数 ======================
Queue *createQueue()
{
    Queue *q = (Queue *)malloc(sizeof(Queue));
    q->front = q->rear = NULL;
    return q;
}

int isEmpty(Queue *q)
{
    return q->front == NULL;
}

void enqueue(Queue *q, int data)
{
    QueueNode *newNode = (QueueNode *)malloc(sizeof(QueueNode));
    newNode->data = data;
    newNode->next = NULL;

    if (q->rear == NULL)
    {
        q->front = q->rear = newNode;
    }
    else
    {
        q->rear->next = newNode;
        q->rear = newNode;
    }
}

int dequeue(Queue *q)
{
    if (isEmpty(q))
    {
        return -1;
    }

    QueueNode *temp = q->front;
    int data = temp->data;
    q->front = q->front->next;

    if (q->front == NULL)
    {
        q->rear = NULL;
    }

    free(temp);
    return data;
}

// ====================== 图的基本操作 ======================

// 1. 创建无向图（邻接表）
void createUDGraph(ALGraph *G)
{
    int i, j, k;
    ArcNode *p;

    printf("创建一个无向图：\n");
    printf("  顶点数：");
    scanf("%d", &G->vexnum);
    printf("  边数：");
    scanf("%d", &G->arcnum);

    // 初始化顶点表
    for (i = 0; i < G->vexnum; i++)
    {
        G->vertices[i].vertex = i;
        G->vertices[i].firstarc = NULL;
    }

    // 建立边表
    printf("  请输入%d条边（格式：顶点1 顶点2）：\n", G->arcnum);
    for (k = 0; k < G->arcnum; k++)
    {
        printf("  第%d条边：", k + 1);
        scanf("%d %d", &i, &j);

        // 检查输入是否合法
        if (i < 0 || i >= G->vexnum || j < 0 || j >= G->vexnum)
        {
            printf("  顶点编号超出范围，请重新输入\n");
            k--;
            continue;
        }

        // 创建边(i,j)
        p = (ArcNode *)malloc(sizeof(ArcNode));
        p->adjvex = j;
        p->nextarc = G->vertices[i].firstarc;
        G->vertices[i].firstarc = p;

        // 创建边(j,i)（因为是无向图）
        p = (ArcNode *)malloc(sizeof(ArcNode));
        p->adjvex = i;
        p->nextarc = G->vertices[j].firstarc;
        G->vertices[j].firstarc = p;
    }

    G->is_directed = 0; // 无向图
    printf("无向图创建完成！\n\n");
}

// 2. 创建有向图（邻接表）
void createDGraph(ALGraph *G)
{
    int i, j, k;
    ArcNode *p;

    printf("创建一个有向图：\n");
    printf("  顶点数：");
    scanf("%d", &G->vexnum);
    printf("  边数：");
    scanf("%d", &G->arcnum);

    // 初始化顶点表
    for (i = 0; i < G->vexnum; i++)
    {
        G->vertices[i].vertex = i;
        G->vertices[i].firstarc = NULL;
    }

    // 建立边表
    printf("  请输入%d条有向边（格式：起点 终点）：\n", G->arcnum);
    for (k = 0; k < G->arcnum; k++)
    {
        printf("  第%d条边：", k + 1);
        scanf("%d %d", &i, &j);

        // 检查输入是否合法
        if (i < 0 || i >= G->vexnum || j < 0 || j >= G->vexnum)
        {
            printf("  顶点编号超出范围，请重新输入\n");
            k--;
            continue;
        }

        // 创建有向边(i,j)
        p = (ArcNode *)malloc(sizeof(ArcNode));
        p->adjvex = j;
        p->nextarc = G->vertices[i].firstarc;
        G->vertices[i].firstarc = p;
    }

    G->is_directed = 1; // 有向图
    printf("有向图创建完成！\n\n");
}

// 3. 输出图的邻接表
void printGraph(ALGraph *G)
{
    int i;
    ArcNode *p;

    printf("图的邻接表表示：\n");
    for (i = 0; i < G->vexnum; i++)
    {
        printf("  顶点%d: ", G->vertices[i].vertex);
        p = G->vertices[i].firstarc;

        while (p != NULL)
        {
            if (G->is_directed)
            {
                printf("%d->%d ", i, p->adjvex);
            }
            else
            {
                printf("(%d,%d) ", i, p->adjvex);
            }
            p = p->nextarc;
        }
        printf("\n");
    }
    printf("\n");
}

// 4. 深度优先遍历（递归）
void DFS(ALGraph *G, int v, int visited[])
{
    ArcNode *p;

    printf("%d ", v);
    visited[v] = 1;

    p = G->vertices[v].firstarc;
    while (p != NULL)
    {
        if (!visited[p->adjvex])
        {
            DFS(G, p->adjvex, visited);
        }
        p = p->nextarc;
    }
}

// 5. 广度优先遍历
void BFS(ALGraph *G, int v, int visited[])
{
    Queue *q = createQueue();
    int w;
    ArcNode *p;

    printf("%d ", v);
    visited[v] = 1;
    enqueue(q, v);

    while (!isEmpty(q))
    {
        w = dequeue(q);
        p = G->vertices[w].firstarc;

        while (p != NULL)
        {
            if (!visited[p->adjvex])
            {
                printf("%d ", p->adjvex);
                visited[p->adjvex] = 1;
                enqueue(q, p->adjvex);
            }
            p = p->nextarc;
        }
    }

    free(q);
}

// 6. 判断无向图是否连通（实验填空部分）
int isConnected(ALGraph *G)
{
    int i;
    int visited[MAX_VERTEX_NUM];
    int flag = 1;

    // 初始化访问数组
    for (i = 0; i < G->vexnum; i++)
    {
        visited[i] = 0;
    }

    // 从顶点0开始深度优先遍历
    DFS(G, 0, visited);

    // 检查是否所有顶点都被访问过
    for (i = 0; i < G->vexnum; i++)
    {
        if (visited[i] == 0)
        {
            flag = 0;
            break;
        }
    }

    return flag;
}

// 7. 计算顶点的出度（有向图）
void calculateOutDegree(ALGraph *G)
{
    int i;
    ArcNode *p;
    int outdegree[MAX_VERTEX_NUM] = {0};
    int zero_outdegree_count = 0;

    printf("各顶点的出度：\n");
    for (i = 0; i < G->vexnum; i++)
    {
        p = G->vertices[i].firstarc;
        while (p != NULL)
        {
            outdegree[i]++;
            p = p->nextarc;
        }

        printf("  顶点%d的出度：%d\n", i, outdegree[i]);

        if (outdegree[i] == 0)
        {
            zero_outdegree_count++;
        }
    }

    printf("\n出度为0的顶点数：%d\n\n", zero_outdegree_count);
}

// 8. 创建固定测试图（实验要求）
ALGraph createTestGraph()
{
    ALGraph G;
    int i, k;
    ArcNode *p;

    // 测试数据：4个顶点，5条无向边（随后双向插入）
    int edges[5][2] = {
        {0, 3}, {0, 1}, {1, 2}, {2, 3}, {0, 2}};
    int edge_count = 5;

    G.vexnum = 4;
    G.arcnum = edge_count * 2; // 无向边在邻接表中存成双倍有向边
    G.is_directed = 0;         // 无向图

    // 初始化顶点表
    for (i = 0; i < G.vexnum; i++)
    {
        G.vertices[i].vertex = i;
        G.vertices[i].firstarc = NULL;
    }

    // 建立边表
    for (k = 0; k < edge_count; k++)
    {
        int from = edges[k][0];
        int to = edges[k][1];

        // 无向边的正向
        p = (ArcNode *)malloc(sizeof(ArcNode));
        p->adjvex = to;
        p->nextarc = G.vertices[from].firstarc;
        G.vertices[from].firstarc = p;

        // 无向边的反向
        p = (ArcNode *)malloc(sizeof(ArcNode));
        p->adjvex = from;
        p->nextarc = G.vertices[to].firstarc;
        G.vertices[to].firstarc = p;
    }

    return G;
}

// ====================== 实验内容测试函数 ======================

// 测试1：基本内容 - 判断无向图是否连通
void test_basic_content()
{
    ALGraph G;
    int visited[MAX_VERTEX_NUM];
    int i;

    printf("========== 实验基本内容 ==========\n");
    printf("1. 判断无向图是否连通\n\n");

    // 创建测试图
    G = createTestGraph();

    // 输出图
    printf("输出图：\n");
    printGraph(&G);

    // 深度优先遍历
    printf("深度优先遍历顺序：");
    for (i = 0; i < G.vexnum; i++)
    {
        visited[i] = 0;
    }
    for (i = 0; i < G.vexnum; i++)
    {
        if (!visited[i])
        {
            DFS(&G, i, visited);
        }
    }
    printf("\n\n");

    // 判断图是否连通
    for (i = 0; i < G.vexnum; i++)
    {
        visited[i] = 0;
    }

    if (isConnected(&G) == 1)
    {
        printf("该图是连通图\n");
    }
    else
    {
        printf("该图不是连通图\n");
    }
    printf("==================================\n\n");
}

// 测试2：拓展提高1 - 创建无向图并实现DFS
void test_extended_1()
{
    ALGraph G;
    int visited[MAX_VERTEX_NUM];
    int i;

    printf("========== 拓展提高1 ==========\n");
    printf("创建无向图并实现深度优先搜索\n\n");

    // 创建无向图
    createUDGraph(&G);

    // 输出图
    printGraph(&G);

    // 深度优先遍历
    printf("深度优先遍历顺序：");
    for (i = 0; i < G.vexnum; i++)
    {
        visited[i] = 0;
    }
    for (i = 0; i < G.vexnum; i++)
    {
        if (!visited[i])
        {
            DFS(&G, i, visited);
        }
    }
    printf("\n\n");

    // 广度优先遍历
    printf("广度优先遍历顺序：");
    for (i = 0; i < G.vexnum; i++)
    {
        visited[i] = 0;
    }
    for (i = 0; i < G.vexnum; i++)
    {
        if (!visited[i])
        {
            BFS(&G, i, visited);
        }
    }
    printf("\n");
    printf("================================\n\n");
}

// 测试3：拓展提高2 - 计算顶点出度
void test_extended_2()
{
    ALGraph G;

    printf("========== 拓展提高2 ==========\n");
    printf("计算有向图中顶点的出度\n\n");

    // 创建有向图
    createDGraph(&G);

    // 输出图
    printGraph(&G);

    // 计算顶点出度
    if (G.is_directed)
    {
        calculateOutDegree(&G);
    }
    else
    {
        printf("注意：这是一个无向图，出度的概念不适用\n\n");
    }
    printf("================================\n\n");
}

// ====================== 主函数 ======================
int main()
{
    printf("================================================\n");
    printf("         数据结构实验四：图的基本操作\n");
    printf("================================================\n\n");

    // 自动运行所有测试
    printf("开始自动运行所有实验内容...\n\n");

    // 测试1：基本内容
    test_basic_content();

    // 测试2：拓展提高1
    waitForEnter("按Enter键继续测试拓展提高1...");
    test_extended_1();

    // 测试3：拓展提高2
    waitForEnter("按Enter键继续测试拓展提高2...");
    test_extended_2();

    printf("================================================\n");
    printf("              所有实验内容测试完成\n");
    printf("================================================\n");

    return 0;
}