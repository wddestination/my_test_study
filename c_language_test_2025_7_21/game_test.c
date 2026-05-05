#include "D:\study_test\c_language_test_2025_7_21\game.h"
// #include "game_shaoleiyouxi.c"  // ！！必须删除此行
// 测试游戏逻辑
void menu()
{
    printf("****************\n");
    printf("**** 1.play ****\n");
    printf("**** 0.exit ****\n");
    printf("****************\n");
}
void game()
{
    char mine[ROWS][COLS];           // 布置好雷的信息
    char show[ROWS][COLS];           // 展示棋盘信息
    intBoard(mine, ROWS, COLS, '0'); // 初始0
    intBoard(show, ROWS, COLS, '*'); // 初始化*
    // 打印棋盘
    // Display(mine, ROW, COL);
    // Display(show, ROW, COL);
    //布置雷
    setMine(mine, ROW, COL);
    Display(show, ROW, COL);
    //排查雷
    Findmine(mine, show, ROW, COL);
}
void test()
{
    int choose;
    srand((unsigned)time(NULL));
    do
    {
        /* code */

        menu();
        printf("请选择\n");
        scanf("%d", &choose);
        switch (choose)
        {
        case 1:
            printf("开始扫雷游戏\n");
            {
                game();
                break;
            }
        case 0:
            printf("成功退出游戏");
            break;
        default:
            printf("选择错误，重新选择");
            break;
        }
    } while (choose);
}
int main()
{
    test();

    return 0;
}