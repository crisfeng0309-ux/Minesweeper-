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

//递归展开函数：翻开一个格子后，如果它周围没有雷，就自动继续展开周围的格子，
//直到碰到有数字的格子或边界才停下，实现"点一下开一片"的效果
static void Expand(char test[ROWS][COLS], char show[ROWS][COLS], int r, int c, int x, int y, int* win)
{
	if (x < 1 || x > r || y < 1 || y > c)  //越界，停止
		return;
	if (show[x][y] != '*')  //已经翻开或被标记过，停止
		return;
	if (test[x][y] == '1')  //是雷，不能展开
		return;

	int count = (int)Getbomb(test, x, y);
	show[x][y] = (char)(count + '0');
	(*win)++;

	if (count == 0)  //周围没有雷，继续向八个方向递归展开
	{
		Expand(test, show, r, c, x - 1, y - 1, win);
		Expand(test, show, r, c, x - 1, y, win);
		Expand(test, show, r, c, x - 1, y + 1, win);
		Expand(test, show, r, c, x, y - 1, win);
		Expand(test, show, r, c, x, y + 1, win);
		Expand(test, show, r, c, x + 1, y - 1, win);
		Expand(test, show, r, c, x + 1, y, win);
		Expand(test, show, r, c, x + 1, y + 1, win);
	}
}

void Findbomb(char test[ROWS][COLS], char show[ROWS][COLS], int r, int c)
{
	int x = 0;
	int y = 0;
	int win = 0;
	time_t start = time(NULL);  //记录开局时间，用于计时
	int elapsed = 0;

	while (win < r * c - EASY_COUNT)  //win等于0时开始排查，win最大为80时已经排查完81个安全格
	{
		elapsed = (int)(time(NULL) - start);
		printf("已用时：%d 秒\n", elapsed);
		printf("输入坐标翻开格子（行 列），标记/取消标记雷（行 列 f），例如：3 5 或 3 5 f\n");
		printf("请输入：");

		char line[64];
		if (fgets(line, sizeof(line), stdin) == NULL)  //整行读取，避免输入非数字导致程序卡死
			break;  //输入流结束（如文件重定向），直接结束本局

		char mark = 0;
		int read = sscanf(line, "%d %d %c", &x, &y, &mark);

		if (read == 3 && (mark == 'f' || mark == 'F' || mark == 'm' || mark == 'M'))
		{
			//标记/取消标记地雷
			if (x >= 1 && x <= r && y >= 1 && y <= c)
			{
				if (show[x][y] == '*')
				{
					show[x][y] = 'F';
					printf("已把 (%d,%d) 标记为雷，再输入一次同样坐标加 f 可取消标记\n", x, y);
				}
				else if (show[x][y] == 'F')
				{
					show[x][y] = '*';
					printf("已取消 (%d,%d) 的标记\n", x, y);
				}
				else
				{
					printf("该位置已经翻开，不能标记\n");
				}
				Showboard(show, r, c);
			}
			else
			{
				printf("坐标非法，请重新输入\n");
			}
			continue;
		}

		if (read < 2)
		{
			printf("输入格式不对，请输入：行 列（标记雷再加 f）\n");
			continue;
		}

		if (x >= 1 && x <= r && y >= 1 && y <= c)
		{
			if (show[x][y] == 'F')  //被标记过的位置不能直接翻开
			{
				printf("该位置已被标记为雷，想翻开请先取消标记\n");
			}
			else if (show[x][y] != '*')  //除去排查过了的情况
			{
				printf("这个坐标你已经排查过啦\n");
			}
			else
			{
				if (test[x][y] == '1')  //是否踩雷
				{
					elapsed = (int)(time(NULL) - start);
					printf("很遗憾，你被炸死了！用时 %d 秒\n", elapsed);
					Showboard(test, ROW, COL);
					break; //break跳出最近一层的while/for/switch循环
				}
				else  //翻开格子，并尝试自动展开一片
				{
					Expand(test, show, r, c, x, y, &win);
					Showboard(show, r, c);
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
		elapsed = (int)(time(NULL) - start);
		printf("恭喜你！排雷成功啦！用时 %d 秒\n", elapsed);
		Showboard(test, ROW, COL);
	}
}
