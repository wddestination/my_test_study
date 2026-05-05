#ifndef GAME_H  // 新增：头文件保护宏
#define GAME_H

#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define ROW 9
#define COL 9
#define ROWS ROW+2
#define COLS COL+2

void intBoard(char board[ROWS][COLS], int rows, int cols,char ch);
void Display(char dis[ROWS][COLS], int row, int col);
void setMine(char board[ROWS][COLS], int row, int col);
void Findmine(char mine[ROWS][COLS], char show[ROWS][COLS], int row, int col);
int  get_mine_count(char mine[ROWS][COLS], int x, int y);  // 修正：第二维改为 COLS

#endif  // GAME_H  // 新增：头文件保护结束