//包含需要用到的系统头文件、常数的声明、封装函数的声明
#pragma once
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
//棋盘大小
#define ROW 9
#define COL 9
//因为需要检测每一个棋子的周围八个格子，棋盘的边缘格子外都需要再多一行
#define ROWS ROW+2
#define COLS COL+2
//雷的数量
#define MINE_COUNT 10

void menu();
void initboard(char board[ROWS][COLS], int rows, int cols, char set);
void displayboard(char board[ROWS][COLS], int row, int col);
void setmine(char mine[ROWS][COLS], int row, int col);
void foundmine(char mine[ROWS][COLS], char show[ROWS][COLS], int row, int col);
void expand(char mine[ROWS][COLS], char show[ROWS][COLS], int row, int col, int x, int y);
