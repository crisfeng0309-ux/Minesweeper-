#define _CRT_SECURE_NO_WARNINGS
#include "game.h" //包含头文件
#include <stdio.h>
//书写打印棋盘函数
void Showboard(char arr[ROWS][COLS], int r, int c)
{
	
	for (int m = 0;m <= c;m++) //打印列坐标
	{
		printf("%d ",m);
	}
	printf("\n");
	
	int i = 1;
	for (i;i <= r;i++)
	{
		printf("%d ", i);  //加上行坐标
		
		for (int x = 1;x <= c;x++)
		{
			
			printf("%c ", arr[i][x]);  //打印字符是%c，打印字符串是%s
		}
		printf("\n");
	}
	printf("\n");
}


//书写初始化函数
void Initboard(char board[ROWS][COLS],int r,int c,char set)
{
	int i = 0;
	for (i;i < r;i++)
	{
		for (int x = 0;x < c;x++)
			board[i][x] = set;
	}

}

//书写安装地雷
void Setbomb(char board[ROWS][COLS], int r, int c)
{
	int count = EASY_COUNT;
	while (count)
	{
		int x = rand() % r + 1;  //生成1-9
		int y = rand() % c + 1;
		if (board[x][y] == '0')  //避免在雷的基础上又安置雷
		{
			board[x][y] = '1';
			count--;
		}
	
	}
}

//采用static目的是不让它暴露在头文件之中。
static size_t Getbomb(char test[ROWS][COLS], int x, int y)  //写一个判断周围雷的个数的函数,size_t表示无符号整型
	//周围1-雷的个数相加即可判断,但相加的全是字符ASCII码值，故还应该减去字符0.
{
	return test[x - 1][y] + test[x - 1][y - 1] + test[x][y - 1] + test[x + 1][y - 1]
		+ test[x + 1][y] + test[x + 1][y + 1] + test[x][y + 1] + test[x - 1][y + 1] - 8*'0';
		
}

void Findbomb(char test[ROWS][COLS], char show[ROWS][COLS], int r, int c)
{
	int x = 0;
	int y = 0;
	int win = 0;
	
	while (win < r*c - EASY_COUNT)  //进入判断的win等于0时，排查了一个。进入判断的n最大为80时，此时排查81次
	{
		printf("请输入要排查坐标(注意是行+列)：");
		scanf("%d %d", &x, &y);
		if (x >= 1 && x <= r && y >= 1 && y <= c)
		{
			if (show[x][y] != '*')  //除去排查过了的情况
			{
				printf("这个坐标你已经排查过啦\n");
			}
			else
			{
				if (test[x][y] == '1')  //是否踩雷
				{
					printf("很遗憾，你被炸死了\n");
					Showboard(test, ROW, COL);
					break; //break跳出最近一层的while/for/switch循环
				}
				else  //统计（x，y）周围有几个雷
				{ 
					int count = Getbomb(test,x,y);
					show[x][y] = char(count) + '0';  //转化为字符存进去,int赋值给char数组的元素就转化为char了
					Showboard(show, ROW,COL);
					win++; //书写胜利条件，排查的次数达到
				}
			}
				
		}
		else
		{
			printf("坐标非法，请重新输入：\n");
		}
	}
	if (win == r * c - EASY_COUNT)
	{
		printf("恭喜你！排雷成功啦\n");
		Showboard(test, ROW, COL);
}
}
