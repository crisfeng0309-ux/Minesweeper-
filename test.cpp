#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
//测试扫雷游戏
#include "game.h" //包含头文件以及其中所有添加的内容
void menu()
{
	printf(".................\n");
	printf(".....1.play......\n");
	printf(".....0.exit......\n");
	printf(".................\n");
	}

void game()
{
//扫雷游戏开始：
	char test[ROWS][COLS];//存放雷的信息
	char show[ROWS][COLS];//存放排查雷的信息
	Initboard(test, ROWS, COLS,'0'); //写函数初始化我们的棋盘
	Initboard(show, ROWS, COLS,'*'); //写函数初始化我要打印的棋盘
	Showboard(show,ROW,COL); //打印棋盘,实际上只打印9*9
	Setbomb(test,ROW,COL);  //放置雷，也是只在9*9上布置
	//Showboard(test, ROW, COL);不能给我看
	Findbomb(test,show,ROW,COL);//排查雷
}



int main()
{
	srand((unsigned int)time(NULL));  //设置随机数种子，强制类型转换并且
	int input = 0;
	do
	{
		menu();
		printf("请选择：");
		char line[64];
		if (fgets(line, sizeof(line), stdin) != NULL)
			sscanf(line, "%d", &input);
		else
			break;  //输入流结束，退出游戏
		switch(input)
		{
		case 1:
			game(); //执行game函数 
			break;
		case 0:
			printf("退出游戏！\n");
			break;
		default:
			printf("选择错误，重新选择！\n");
			break;
		}
	} while (input);
	return 0;
}
