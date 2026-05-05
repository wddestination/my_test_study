#include "D:\study_test\c_language_test_2025_7_21\game.h"
void intBoard(char board[ROWS][COLS], int rows, int cols, char ch)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            board[i][j] = ch;
        }
    }
}
void Display(char dis[ROWS][COLS], int row, int col)
{
    printf("******扫雷游戏**********\n");

    for (int j = 0; j <= row; j++)
    {
        printf("%d ", j);
    }
    printf("\n");
    for (int i = 1; i <= row; i++)
    {

        printf("%d ", i);
        for (int j = 1; j <= col; j++)
        {
            printf("%c ", dis[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}
void setMine(char board[ROWS][COLS], int row, int col)
{
    // 布置10个雷
    int count = 10;
    while (count)
    {
        int x, y;
        x = rand() % row + 1;
        y = rand() % col + 1;
        if (board[x][y] == '0')
        {
            board[x][y] = '1';
            count--;
        }
    }
}
void Findmine(char mine[ROWS][COLS], char show[ROWS][COLS], int row, int col)
{

    int input_x;
    int input_y;
    while (1)
    {
        printf("请输入要排查的数的坐标:\n");
        scanf("%d %d", &input_x, &input_y);
        if (input_x >= 1 && input_x <= row && input_y >= 1 && input_y <= col)
        {
            if (mine[input_x][input_y] == '1')
            {
                printf("很遗憾，你被炸死了！\n");
                Display(mine, ROW, COL);
                break;
            }
            else
            {
                // 统计这个坐标附近有几个雷
                int count = get_mine_count(mine, input_x, input_y);
                show[input_x][input_y] = count + '0';
                Display(show, ROW,COL);
            }
        }
        else
            printf("请重新输入正确坐标：\n");
    }
}
// 修正：数组第二维改为 COLS
int get_mine_count(char mine[ROWS][COLS], int x, int y)
{
    return mine[x - 1][y - 1] + mine[x - 1][y] + mine[x - 1][y + 1] 
         + mine[x][y - 1] + mine[x][y + 1] 
         + mine[x + 1][y - 1] + mine[x + 1][y] + mine[x + 1][y + 1] - 8 * '0';
}