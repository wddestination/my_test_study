#include <stdio.h>
#include <string.h>
#define MAXN 105

int main()
{
    char is_friend[MAXN][MAXN];
    char is_enemy[MAXN][MAXN];
    memset(is_friend, 0, sizeof(is_friend));
    memset(is_enemy, 0, sizeof(is_enemy));
    int n, p, q;
    scanf("%d%d%d", &n, &p, &q);
    for (int i = 0; i < p; i++)
    {
        int u, v;
        scanf("%d%d", &u, &v);
        is_friend[u][v] = is_friend[v][u] = 1;
    }
    for (int i = 0; i < q; i++)
    {
        int u, v;
        scanf("%d%d", &u, &v);
        is_enemy[u][v] = is_enemy[v][u] = 1;
    }
    int ans = 0;
    for (int u = 1; u <= n; u++)
    {
        for (int v = u + 1; v <= n; v++)
        {
            if (is_friend[u][v])
            {
                ans++;
            }
            else if (is_enemy[u][v])
            {
            }
            else
            {
                int flag = 0;
                for (int w = 1; w <= n; w++)
                {
                    if ((is_friend[u][w] && is_enemy[v][w]) || (is_friend[v][w] && is_enemy[u][w]))
                    {
                        flag = 1;
                        break;
                    }
                }
                if (!flag)
                {
                    ans++;
                }
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}