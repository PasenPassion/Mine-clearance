#include"game.h"
//游戏执行的全流程
void game()
{
	//按流程依次执行game.c中的函数
	char mine[ROWS][COLS] = { 0 };
	char show[ROWS][COLS] = { 0 };
	initboard(mine, ROWS, COLS, '0');
	initboard(show, ROWS, COLS, '*');
	setmine(mine, ROW, COL);
	displayboard(show, ROW, COL);
	foundmine(mine, show, ROW, COL);
}
int main()
{
	int input = 0;
	//随机数生成器，后面需要随机生成雷的坐标
	srand(time(NULL));
	//do_while语句至少打印一次菜单，然后玩家可选择是否退出
	do
	{
		//打印菜单
		menu();
		printf("请选择：");
		scanf_s("%d", &input);
		//用Switch语句执行三种可能情况对应的事件
		switch (input)
		{
		case 1:
			game();
			break;
		case 0:
			printf("已退出\n");
			break;
		default:
			printf("输入错误，请重新输入\n");
			break;
		}
	} while (input);
	return 0;
}