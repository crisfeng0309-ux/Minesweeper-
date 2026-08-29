#pragma once
#define ROW 9  //比方说我想把棋盘大小改动，我只需要修改ROW，COL就可以了 
#define COL 9
#define ROWS ROW+2
#define COLS COL+2  //便于调节棋盘大小
#include <stdlib.h>
#include <time.h>
#define EASY_COUNT 10
void Showboard(char arr[ROWS][COLS], int r, int c);
//在头文件声明函数时应当定义参数,r表示行，c表示列

void Initboard(char board[ROWS][COLS], int r, int c,char set);
//初始化数组,数组类型，数组名，行数，列数，初始化哪个值

//放置雷
void Setbomb(char board[ROWS][COLS], int r, int c);

//排查雷
void Findbomb(char board[ROWS][COLS], char show[ROWS][COLS], int r, int c); 
