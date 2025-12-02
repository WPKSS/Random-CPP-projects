#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include <stdlib.h>
#include <string.h>
#include "conio2.h"
#define OFFSETX 70 // board x offset
#define OFFSETY 0 // board y offset
#define INTERFACEX  1 // interface x positon
#define INTERFACEY  0 // interface y position

void clearMemoryBoard(int** board, int size_Y)
{
	for (int i = 0; i < size_Y; i++)
	{
		delete[] board[i];
	}
	delete[] board;
}

void clearMemoryChecked(bool** checked, int size_Y)
{
	for (int i = 0; i < size_Y; i++)
	{
		delete[] checked[i];
	}
	delete[] checked;
}

void drawBoard(int sizeX, int sizeY, int** board)
{
	textcolor(7);
	for (int i = 1 + OFFSETX; i < sizeX*2 + OFFSETX; i++)
	{
		for (int j = 2 + OFFSETY; j < sizeY + 2 + OFFSETY; j++) 
		{
			if (i == 1 + OFFSETX || i == sizeX*2 - 1 + OFFSETX)
			{
				gotoxy(i, j);
				cputs("|");
			}
			if (j == 2 + OFFSETY || j == sizeY+1 + OFFSETY)
			{
				gotoxy(i, j);
				cputs("-");
			}
		}
	}
}

void info(int zn, char txt[], int posX, int posY, int zero, int turn, int flag)
{
	gotoxy(INTERFACEX, INTERFACEY + 1);
	cputs("q = exit");
	gotoxy(INTERFACEX, INTERFACEY + 2);
	cputs("cursors = moving");
	gotoxy(INTERFACEX, INTERFACEY + 3);
	cputs("esc = cancel color");
	gotoxy(INTERFACEX, INTERFACEY + 4);
	cputs("enter = confirm action");
	gotoxy(INTERFACEX, INTERFACEY + 5);
	cputs("i = put the stone down");
	gotoxy(INTERFACEX, INTERFACEY + 6);
	cputs("n = new game");
	gotoxy(INTERFACEX, INTERFACEY + 7);
	cputs("s = save the game");
	gotoxy(INTERFACEX, INTERFACEY + 8);
	cputs("l = load the game");
	gotoxy(INTERFACEX, INTERFACEY + 9);
	cputs("f = end the game");
	gotoxy(INTERFACEX, INTERFACEY + 10);
	if(turn == 1 && flag == -1)cputs("e = to edit beginning board");
	else if (turn == 1 && flag == 1)
	{
		textcolor(4);
		cputs("press e to again to finish");
		textcolor(7);
	}
	gotoxy(INTERFACEX, INTERFACEY + 12);
	sprintf(txt, "Position [%d,%d]", posX, posY);
	cputs(txt);
	gotoxy(INTERFACEX, INTERFACEY + 13);
	cputs("Zrobione podpunkty: a,b,c,d,e,f,h,j,k");
	gotoxy(INTERFACEX, INTERFACEY + 14);
	cputs("Mateusz Gwiazdzinski, 189042");
}

void drawStones(int** board, int size_X, int size_Y) 
{
	for (int i = 0; i < size_Y; i++)
	{
		for (int j = 0; j < size_X; j++)
		{
			if (board[i][j] == 1)
			{
				gotoxy(j * 2 + OFFSETX + 1, i + 2 + OFFSETY);
				textcolor(4);
				cputs("o");
			}
			else if (board[i][j] == 2)
			{
				gotoxy(j * 2 + OFFSETX + 1, i + 2 + OFFSETY);
				textcolor(3);
				cputs("o");
			}
		}
	}
}

void saveGame(int** board, int player, int size_X, int size_Y)
{
	FILE* fd = NULL;
	gotoxy(INTERFACEX, INTERFACEY + 7);
	textcolor(5);
	cputs("write name of your save file: ");
	char xd[300];
	int k = 1;
	int f = 0;
	_setcursortype(_NORMALCURSOR);
	int zn;
	do {
		zn = getch();
		if (zn == 0)
		{
			continue;
		}
		int x = wherex();
		int y = wherey();
		if (zn == 0x0d) //enter
		{
			k = 0;
			xd[f] = '.'; xd[f+1] = 't'; xd[f+2] = 'x'; xd[f+3] = 't';
			xd[f+4] = '\0';
			break;
		}
		else if (zn == 0x08) //backspace
		{
			if (f == 0)
			{
				continue;
			}
			if (f > 0)f--;
			gotoxy(x-1, y);
			putch('\0');
			xd[f] = '\0';
		}
		else if (zn == 0x1b)
		{
			return;
		}
		if (zn != 0x08)
		{
			xd[f] = zn;
			f++;
		}
		gotoxy(x, y);
		putch(zn);
	} while (k != 0);
	fd = fopen(xd, "w+");
	fprintf(fd, "%d\n", player);
	fprintf(fd, "%d %d\n", size_X, size_Y);
	for (int i = 0; i < size_Y; i++)
	{
		for (int j = 0; j < size_X; j++)
		{
			fprintf(fd, "%d", board[i][j]);
		}
		fprintf(fd, "\n");
	}
	fclose(fd);
	_setcursortype(_NOCURSOR);
	return;
}

int** loadGame(int** board, int& player, int& size_X, int& size_Y)
{
	FILE* fd = NULL;
	gotoxy(INTERFACEX, INTERFACEY + 8);
	textcolor(5);
	cputs("write name of your save file: ");
	char xd[300];
	int k = 1;
	int f = 0;
	_setcursortype(_NORMALCURSOR);
	int zn;
	do {
		zn = getch();
		if (zn == 0)
		{
			continue;
		}
		int x = wherex();
		int y = wherey();
		if (zn == 0x0d) //ENTER
		{
			k = 0;
			xd[f] = '.'; xd[f + 1] = 't'; xd[f + 2] = 'x'; xd[f + 3] = 't';
			xd[f + 4] = '\0';
			break;
		}
		else if (zn == 0x08)//BACKSPACE
		{
			if (f == 0)
			{
				continue;
			}
			if (f > 0)f--;
			gotoxy(x - 1, y);
			putch('\0');
			xd[f] = '\0';
		}
		else if (zn == 0x1b)
		{
			return board;
		}
		if (zn != 0x08)
		{
			xd[f] = zn;
			f++;
		}
		gotoxy(x, y);
		putch(zn);
	} while (k != 0);
	fd = fopen(xd, "r");
	if (fd == NULL)
	{
		gotoxy(INTERFACEX, INTERFACEY);
		clreol();
		cputs("file doesn't exist, tap ENTER to retry");
		_setcursortype(_NOCURSOR);
		drawBoard(size_X, size_Y, board);
		drawStones(board, size_X, size_Y);
		zn = getch();
		while (zn != 0x0d)
		{
			zn = getch();
		}
		if (zn == 0x0d)
		{
			gotoxy(1, 8);
			clreol();
			drawBoard(size_X, size_Y, board);
			drawStones(board, size_X, size_Y);
			board = loadGame(board, player, size_X, size_Y);
		}
		return board;
	}
	else
	{
		int c;
		c = fgetc(fd) - '0';
		player = c;
		char mapX[3];
		char mapY[3];
		int k = 0;
		c = fgetc(fd);
		while (1)
		{
			c = fgetc(fd);
			if (c == ' ')
			{
				break;
			}
			mapX[k] = c;
			k++;
		}
		mapX[k] = '\0';
		k = 0;
		while (1)
		{
			c = fgetc(fd);
			if (c == '\n')
			{
				break;
			}
			mapY[k] = c;
			k++;
		}
		mapY[k] = '\0';
		int map_Y, map_X;
		sscanf(mapX, "%d", &map_X); sscanf(mapY, "%d", &map_Y);
		clearMemoryBoard(board, size_Y);
		size_Y = map_Y; size_X = map_X;
		board = new int* [size_Y];
		for (int i = 0; i < size_Y; i++)
		{
			board[i] = new int[size_X];
		}
		for (int i = 0; i < size_Y; i++)
		{
			for (int j = 0; j < size_X; j++)
			{
				board[i][j] = 0;
			}
		}
		for (int i = 0; i < size_Y; i++)
		{
			for (int j = 0; j < size_X; j++)
			{
				c = fgetc(fd) -'0';
				if (feof(fd))
				{
					break;
				}
				board[i][j] = c;
			}
			fprintf(fd, "\n");
		}
	}
	fclose(fd);
	drawBoard(size_X, size_Y, board);
	_setcursortype(_NOCURSOR);
	return board;
}

void selectMapSize(int& size_X, int& size_Y)
{
	int x = INTERFACEX + 1; int y = INTERFACEY + 6;
	textcolor(7);
	int zn;
	do {
		clrscr();
		gotoxy(INTERFACEX, INTERFACEY + 6);
		cputs("[ ] 9x9 map");
		gotoxy(INTERFACEX, INTERFACEY + 7);
		cputs("[ ] 13x13 map");
		gotoxy(INTERFACEX, INTERFACEY + 8);
		cputs("[ ] 19x19 map");
		gotoxy(INTERFACEX, INTERFACEY + 9);
		cputs("[ ] custom map");
		gotoxy(INTERFACEX, INTERFACEY + 10);
		cputs("click ENTER to confirm");
		gotoxy(x, y);
		putch('o');
		zn = getch();
		if (zn == 0x48)
		{
			if(y > INTERFACEY + 6)y--;
		}
		else if (zn == 0x50)
		{
			if( y < INTERFACEY + 9)y++;
		}
	} while (zn != 0x0d);
	if (y == INTERFACEY + 6)
	{
		size_Y = 9;
		size_X = 9;
	}
	else if (y == INTERFACEY + 7)
	{
		size_Y = 13;
		size_X = 13;
	}
	else if (y == INTERFACEY + 8)
	{
		size_Y = 19;
		size_X = 19;
	}
	else if ( y == INTERFACEY + 9)
	{
		clrscr();
		gotoxy(INTERFACEX, INTERFACEY + 1);
		cputs("max size is: 99x99");
		gotoxy(INTERFACEX, INTERFACEY + 2);
		cputs("Type your map size");
		gotoxy(INTERFACEX, INTERFACEY + 3);
		cputs("X: ");
		gotoxy(INTERFACEX, INTERFACEY + 4);
		cputs("Y: ");
		char sizeX[4];
		char sizeY[4];
		int k = 1;
		int f = 0;
		x = INTERFACEX + 3; y = INTERFACEY + 3;
		gotoxy(x, y);
		_setcursortype(_NORMALCURSOR);
		do {
			zn = getch();
			if ((zn >= 48 && zn <= 57) || zn == 0x0d || zn == 0x08)
			{
				if (zn == 0x0d) //ENTER
				{
					if (f == 0)
					{
						continue;
					}
					if (y == INTERFACEY + 3)
					{
						y = INTERFACEY + 4;
						x = INTERFACEX + 3;
						gotoxy(x, y);
						sizeX[f] = '\0';
						f = 0;
					}
					else if (y == INTERFACEY + 4)
					{
						sizeY[f] = '\0';
						break;
					}
				}
				else if (zn == 0x08)//BACKSPACE
				{
					if (f == 0)
					{
						continue;
					}
					if (f > 0)f--;
					gotoxy(x - 1, y);
					putch('\0');
					if (y == INTERFACEY + 3)
					{
						sizeX[f] = '\0';
					}
					else
					{
						sizeY[f] = '\0';
					}
					gotoxy(x-1, y);
				}
				else 
				{
					if (f < 2)
					{
						if (y == INTERFACEY + 3)
						{
							sizeX[f] = (char)zn;
							f++;
							putch(zn);
						}
						else if (y == INTERFACEY + 4)
						{
							sizeY[f] = (char)zn;
							f++;
							putch(zn);
						}
					}
				}
			}
			if (zn == 0)
			{
				continue;
			}
			x = wherex();
			gotoxy(x, y);
		} while (k != 0);
		sscanf(sizeX, "%d", &size_X); sscanf(sizeY, "%d", &size_Y);
		_setcursortype(_NOCURSOR);
	}
}

int checkSuicide(int** board, int size_X, int size_Y, int player, int posX, int posY, int check, bool** checked, bool ifKill, bool kill, float& pointsFirst, float& pointsSecond)
{
	if (check == 0)
	{
		checked = new bool* [size_Y];
		for (int i = 0; i < size_Y; i++)
		{
			checked[i] = new bool[size_X];
		}
		for (int i = 0; i < size_Y; i++)
		{
			for (int j = 0; j < size_X; j++)
			{
				checked[i][j] = false;
			}
		}
	}
	board[posY - 1][posX - 1] = player;
	if (ifKill == true)
	{
		if (player == 1)
		{
			player = 2;
		}
		else
		{
			player = 1;
		}
		if (posY - 2 >= 0)
		{
			if (board[posY - 2][posX - 1] == player)
			{
				if (checkSuicide(board, size_X, size_Y, player, posX, posY-1, 0, checked, 0, 0, pointsFirst, pointsSecond) == 0)
				{
					checkSuicide(board, size_X, size_Y, player, posX, posY-1, 0, checked, 0, 1, pointsFirst, pointsSecond);
				}
			}
		}
		if (posX < size_X)
		{
			if (board[posY - 1][posX] == player)
			{
				if (checkSuicide(board, size_X, size_Y, player, posX+1, posY, 0, checked, 0, 0, pointsFirst, pointsSecond) == 0)
				{
					checkSuicide(board, size_X, size_Y, player, posX+1, posY, 0, checked, 0, 1, pointsFirst, pointsSecond);
				}
			}
		}
		if (posX - 2 >= 0)
		{
			if (board[posY - 1][posX - 2] == player)
			{
				if (checkSuicide(board, size_X, size_Y, player, posX-1, posY, 0, checked, 0, 0, pointsFirst, pointsSecond) == 0)
				{
					checkSuicide(board, size_X, size_Y, player, posX-1, posY, 0, checked, 0, 1, pointsFirst, pointsSecond);
				}
			}
		}
		if (posY < size_Y)
		{
			if (board[posY][posX - 1] == player)
			{
				if (checkSuicide(board, size_X, size_Y, player, posX, posY+1, 0, checked, 0, 0, pointsFirst, pointsSecond) == 0)
				{
					checkSuicide(board, size_X, size_Y, player, posX, posY+1, 0, checked, 0, 1, pointsFirst, pointsSecond);
				}
			}
		}
		if (player == 1)
		{
			player = 2;
		}
		else
		{
			player = 1;
		}
		board[posY - 1][posX - 1];
		return 0;
	}
	if (posY - 2 >= 0)
	{
		if (board[posY - 2][posX - 1] == 0)
		{
			if (check == 0)
			{
				clearMemoryChecked(checked, size_Y);
			}
			return 1;
		}
	}
	if (posX < size_X)
	{
		if (board[posY - 1][posX] == 0)
		{
			if (check == 0)
			{
				clearMemoryChecked(checked, size_Y);
			}
			return 1;
		}
	}
	if (posX - 2 >= 0)
	{
		if (board[posY - 1][posX - 2] == 0)
		{
			if (check == 0)
			{
				clearMemoryChecked(checked, size_Y);
			}
			return 1;
		}
	}
	if (posY < size_Y)
	{
		if (board[posY][posX - 1] == 0)
		{
			if (check == 0)
			{
				clearMemoryChecked(checked, size_Y);
			}
			return 1;
		}
	}
	checked[posY - 1][posX - 1] = true;
	if (posY - 2 >= 0)
	{
		if (board[posY - 2][posX - 1] == player && checked[posY - 2][posX - 1] == false)
		{
			if (kill == 0)
			{
				if (checkSuicide(board, size_X, size_Y, player, posX, posY - 1, ++check, checked, 0, 0, pointsFirst, pointsSecond) == 1)
				{
					check--;
					return 1;
				}
			}
			else
			{
				checkSuicide(board, size_X, size_Y, player, posX, posY - 1, ++check, checked, 0, 1, pointsFirst, pointsSecond);
				if (board[posY - 2][posX - 1] != 0)
				{
					if (player == 1)
					{
						pointsSecond += 1;
					}
					else
					{
						pointsFirst += 1;
					}
					board[posY - 2][posX - 1] = 0;
				}
			}
		}
	}
	if (posX < size_X)
	{
		if (board[posY - 1][posX] == player && checked[posY - 1][posX] == false)
		{
			if (kill == 0)
			{
				if (checkSuicide(board, size_X, size_Y, player, posX + 1, posY, ++check, checked, 0, 0, pointsFirst, pointsSecond) == 1)
				{
					check--;
					return 1;
				}
			}
			else
			{
				checkSuicide(board, size_X, size_Y, player, posX + 1, posY, ++check, checked, 0, 1, pointsFirst, pointsSecond);
				if (board[posY - 1][posX] != 0)
				{
					if (player == 1)
					{
						pointsSecond += 1;
					}
					else
					{
						pointsFirst += 1;
					}
				}
				board[posY - 1][posX] = 0;
			}
		}
	}
	if (posX - 2 >= 0)
	{
		if (board[posY - 1][posX - 2] == player && checked[posY - 1][posX - 2] == false)
		{
			if (kill == 0)
			{
				if (checkSuicide(board, size_X, size_Y, player, posX - 1, posY, ++check, checked, 0, 0, pointsFirst, pointsSecond) == 1)
				{
					check--;
					return 1;
				}
			}
			else
			{
				checkSuicide(board, size_X, size_Y, player, posX - 1, posY, ++check, checked, 0, 1, pointsFirst, pointsSecond);
				if (board[posY - 1][posX - 2] != 0)
				{
					if (player == 1)
					{
						pointsSecond += 1;
					}
					else
					{
						pointsFirst += 1;
					}
				}
				board[posY - 1][posX - 2] = 0;
			}
		}
	}
	if (posY < size_Y)
	{
		if (board[posY][posX - 1] == player && checked[posY][posX - 1] == false)
		{
			if (kill == 0)
			{
				if (checkSuicide(board, size_X, size_Y, player, posX, posY + 1, ++check, checked, 0, 0, pointsFirst, pointsSecond) == 1)
				{
					check--;
					return 1;
				}
			}
			else
			{
				checkSuicide(board, size_X, size_Y, player, posX, posY + 1, ++check, checked, 0, 1, pointsFirst, pointsSecond);
				if (board[posY][posX - 1] != 0)
				{
					if (player == 1)
					{
						pointsSecond += 1;
					}
					else
					{
						pointsFirst += 1;
					}
				}
				board[posY][posX - 1] = 0;
			}
		}
	}
	if (kill == 1)
	{
		if (player == 1)
		{
			pointsSecond += 1;
		}
		else
		{
			pointsFirst += 1;
		}
		board[posY - 1][posX - 1] = 0;
	}
	if (check == 0)
	{
		board[posY - 1][posX - 1] = 0;
		clearMemoryChecked(checked, size_Y);
	}
	return 0;
}

int main() {
	int zn = 0, x = 1 + OFFSETX, y = 2 + OFFSETY, attr = 5, back = 0, zero = 0, posX = 1, posY = 1, player = 1, turn = 1, flag = -1, size_X, size_Y;
	float pointsFirst = 0, pointsSecond = 6.5;
	char txt[32];
#ifndef __cplusplus
	Conio2_Init();
#endif
	_setcursortype(_NOCURSOR);
	settitle("Mateusz Gwiazdzinski, 189042");
	selectMapSize(size_X, size_Y);
	struct text_info infoBoard;
	gettextinfo(&infoBoard);
	int** board = new int* [size_Y];
	bool** checked = new bool* [size_Y];
	for (int i = 0; i < size_Y; i++)
	{
		board[i] = new int[size_X];
		checked[i] = new bool[size_X];
	}
	for (int i = 0; i < size_Y; i++)
	{
		for (int j = 0; j < size_X; j++)
		{
			board[i][j] = 0;
		}
	}
	do {
		_setcursortype(_NOCURSOR);
		textbackground(BLACK);
		clrscr();
		textcolor(7);
		info(zn, txt, posX, posY, zero, turn, flag);
		drawBoard(size_X, size_Y, board);
		drawStones(board, size_X, size_Y);
		gotoxy(x, y);
		textcolor(attr);
		textbackground(back);
		putch('o');
		zero = 0;
		zn = getch();
		if(zn == 0) {
			zero = 1;		
			zn = getch();		
			if (flag == 1)
			{
				player = 1;
			}
			if (zn == 0x48)
			{
				if (posY - 1 >= 1)
				{
					y--;
					posY--;
				}
			}
			else if (zn == 0x50)
			{
				if (posY + 1 <= size_Y)
				{
					y++;
					posY++;
				}
			}
			else if (zn == 0x4b)
			{
				if (posX - 1 >= 1)
				{
					x = x - 2;
					posX--;
				}
			}
			else if (zn == 0x4d) 
			{
				if (posX + 1 <= size_X)
				{
					x = x + 2;
					posX++;
				}
			}
		} 
		else if (zn == 0x69) // i
		{
			do {
				zn = getch();
				if (zn == 0x0d)
				{
					if (player == 1)
					{
						if (board[posY - 1][posX - 1] == 0)
						{
							checkSuicide(board, size_X, size_Y, player, posX, posY, 0, checked, 1, 0, pointsFirst, pointsSecond);
							if (checkSuicide(board, size_X, size_Y, player, posX, posY, 0, checked, 0, 0, pointsFirst, pointsSecond) == 1)
							{
								board[posY - 1][posX - 1] = 1;
								player = 2;
							}
							else
							{
								board[posY - 1][posX - 1] = 0;
							}
						}
					}
					else
					{
						if (board[posY - 1][posX - 1] == 0)
						{
							checkSuicide(board, size_X, size_Y, player, posX, posY, 0, checked, 1, 0, pointsFirst, pointsSecond);
							if (checkSuicide(board, size_X, size_Y, player, posX, posY, 0, checked, 0, 0, pointsFirst, pointsSecond) == 1)
							{
								board[posY - 1][posX - 1] = 2;
								player = 1;
							}
							else
							{
								board[posY - 1][posX - 1] = 0;
							}
						}
					}
					if (flag == -1) turn++;
				}
				else if (zn == 0x1b)
				{
					break;
				}
			} while (zn != 0x0d);
		}
		else if (zn == 0x6e) //n
		{
			clrscr();
			clearMemoryBoard(board, size_Y);
			selectMapSize(size_X, size_Y);
			board = new int* [size_Y];
			for (int i = 0; i < size_Y; i++)
			{
				board[i] = new int[size_X];
			}
			for (int i = 0; i < size_Y; i++)
			{
				for (int j = 0; j < size_X; j++)
				{
					board[i][j] = 0;
				}
			}
			x = OFFSETX + 1; posX = 1;
			y = OFFSETY + 2; posY = 1;
			turn = 1;
			flag = -1;
			player = 1;
		}
		else if (zn == 0x73)//s
		{
			saveGame(board, player, size_X, size_Y);
			_setcursortype(_NOCURSOR);
		}
		else if (zn == 0x6c)//l
		{
			board = loadGame(board, player, size_X, size_Y);
			turn++;
			x = OFFSETX + 1; posX = 1;
			y = OFFSETY + 2; posY = 1;
			_setcursortype(_NOCURSOR);
		}
		else if (zn == 0x65 && turn == 1) //e
		{
			if (flag == 1)
			{
				turn++;
				flag = -1;
				player = 2;
				pointsSecond = 0.5;
				continue;
			}
			flag = 1;
		}
		else if (zn == 0x66) // f
		{
			char end[40];
			gotoxy(INTERFACEX, INTERFACEY + 16);
			cputs("game has concluded");
			gotoxy(INTERFACEX, INTERFACEY + 17);
			sprintf(end, "Player first score: %.1f", pointsFirst);
			cputs(end);
			gotoxy(INTERFACEX, INTERFACEY + 18);
			sprintf(end, "Player second score: %.1f", pointsSecond);
			cputs(end);
			gotoxy(INTERFACEX, INTERFACEY + 19);
			cputs("press q to quit the game");
			do {
				zn = getch();
			} while (zn != 'q');
		}
	} while (zn != 'q');
	clearMemoryBoard(board, size_Y);
	clearMemoryChecked(checked, size_Y);
	_setcursortype(_NORMALCURSOR);
	return 0;
	}
