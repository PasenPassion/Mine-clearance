#include"game.h"
//所有需要用到的自定义函数
void menu()
{
	printf("************************************\n");
	printf("************   1.play   ************\n");
	printf("************   0.exit   ************\n");
	printf("************************************\n");
}
//用‘0’和‘1’分别表示无雷和有雷
//初始化两个棋盘，雷盘全为0，玩家盘全为*
void initboard(char board[ROWS][COLS], int rows, int cols, char set)
{
	int i = 0;
	int j = 0;
	for (i = 0; i < rows; i++)
	{
		for (j = 0; j < cols; j++)
		{
			//用char类型的set可以用该函数同时初始化两个棋盘，int类型的set只能初始化雷盘
			board[i][j] = set;
		}
	}
}
//打印棋盘
void displayboard(char board[ROWS][COLS], int row, int col)
{
	int i = 0;
	int j = 0;
	//给第一行注上序号
	for (i = 0; i <= col; i++)
	{
		//开头左边留白，每个数字间有一定空隙
		if (i == 0)
			printf("  %d     ", i);
		else
			printf("%d     ", i);
	}
	printf("\n-------------------------------------------------------------\n");
	//注意数字上下对齐
	for (i = 1; i <= row; i++)
	{
		printf("  %d  |",i);
		for (j = 1; j <= col; j++)
		{
			printf("  %c  |", board[i][j]);
		}
		printf("\n-------------------------------------------------------------\n");
	}
}
//埋雷
void setmine(char mine[ROWS][COLS], int row, int col)
{
	int count = MINE_COUNT;
	//雷有几个就循环执行几次该函数
	while (count)
	{
		//确保雷的坐标范围为1~9
		int x = rand() % row + 1;
		int y = rand() % col + 1;
		//在无雷区置雷，避免重复置雷
		if (mine[x][y] == '0')
		{
			mine[x][y] = '1';
			count--;
		}
	}
}
//检索玩家排查的格子周边的八个格子
static int get_mine_count(char mine[ROWS][COLS], int x, int y)
{
	//通过ASCII码的加减结果确定周边是否有雷
	return mine[x - 1][y - 1] + mine[x - 1][y] + mine[x - 1][y + 1]
		+ mine[x][y - 1] + mine[x][y + 1]
		+ mine[x + 1][y - 1] + mine[x + 1][y] + mine[x + 1][y + 1] - 7 * '0';
}
//玩家排查过程
void foundmine(char mine[ROWS][COLS], char show[ROWS][COLS], int row, int col)
{
	int x = 0;
	int y = 0;
	int knowncount = 0;
	printf("雷数：10\t【找出所有无雷区即为游戏胜利】\n");
	//可见的格子数与雷数总和小于棋盘总格数时执行函数,如果成功排雷则最后一次刚好相等跳出循环
	while (MINE_COUNT + knowncount < row * col )
	{
		//定义可见的格子数量
		knowncount = 0;
		printf("请选择要排查的坐标（坐标间用空格隔开）：");
		scanf_s("%d %d", &x, &y);
		if (x >= 1 && x <= 9 && y >= 1 && y <= 9)
		{
			if (mine[x][y] == '1')
			{
				printf("啊，是雷！你被炸死了！\n");
				//打印雷盘
				displayboard(mine, row, col);
				break;
			}
			else
			{
				expand(mine, show, row, col, x, y);
				for (int i = 1; i <= 9; i++)
				{
					for (int j = 1; j <= 9; j++)
					{
						//计算已知格子数量
						if (show[i][j] != '*')
							knowncount++;
					}
				}
				displayboard(show, row, col);
			}
		}
		else
		{
			printf("输入的坐标不合法，请重新输入\n");
		}
	}
	//找出了所有非雷区则游戏胜利
	if (knowncount == row * col - MINE_COUNT)
		printf("恭喜你，排雷成功！！！\n\n\n");
}
//用递归的方式去扩展区域
void expand(char mine[ROWS][COLS], char show[ROWS][COLS], int row, int col, int x, int y)
{
	//当所排查的格子周边八个格子无雷时执行函数
	if (get_mine_count(mine, x, y) == '0')
	{
		show[x][y] = ' ';
		int i = 0;
		int j = 0;
		//看所排查格子周边的八个格子的周边是否有雷，用递归的方式去扩展已知区域
		for (i = x - 1; i <= x + 1; i++)
		{
			for (j = y - 1; j <= y + 1; j++)
			{
				if (show[i][j] == '*' && i > 0 && i <= row && j > 0 && j <= col)
				{
					expand(mine, show, row, col, i, j);
				}
			}
		}
	}
	else
	{
		//若周边有雷则显示雷数
		show[x][y] = get_mine_count(mine, x, y) ;
	}
}


