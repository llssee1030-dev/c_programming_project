#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "gui_func.h"
#include <windows.h>

void set_color(int text_color, int bg_color) {
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(hConsole, (bg_color << 4) | text_color);
}

extern struct player_input input;
extern struct cell board[][17];
extern int size;


int select_difficulty(void) {   //1: Easy, 2: Normal, 3: Hard 반환
	int diff;

	do {
		printf("난이도를 입력하시오(1. Easy, 2. Normal, 3. Hard): ");
		scanf_s(" %d", &diff);
		if (diff < 1 || diff > 3) {
			printf("1~3 중에서 입력하시오.\n\n");
		}
		else {
			return diff;
		}
	} while (diff < 1 || diff > 3);
}

int ask_restart(void) {   //1: 재시작, 2: 종료 반환
	int re;

	do {
		printf("게임을 다시 진행하시겠습니까?(1. Yes, 2. No): ");
		scanf_s(" %d", &re);

		if (re != 1 && re != 2) {
			printf("1 혹은 2를 입력하시오.\n\n");
		}
		else {
			return re;
		}
	} while (re != 1 && re != 2);
}



int start_game(int difficulty) // 난이도에 따라 맵 칸수 반환
{
	switch (difficulty) {
	case EASY:
		return 10;
	case NORMAL:
		return 16;
	case HARD:
		return 17;
	default:
		return 0;
	}
}


int check_game_status(struct player_input input, struct cell board[17][17], int size)
{
	if (board[input.row][input.col].mine == 1 && input.action == 1) // 선택한 칸 = 지뢰
	{
		set_color(4, 0);
		printf("\n패배\n");
		set_color(7, 0);
		return LOSE;
	}

	int i, j;
	for (i = 0; i < size; i++)
	{
		for (j = 0; j < size; j++)
		{
			if (board[i][j].mine == 0 && board[i][j].opened == 0) // 지뢰 없는 칸 미공개 상태 존재
			{
				return PLAYING;
			}
		}
	}
	set_color(10, 0);
	printf("\n승리!\n");
	set_color(7, 0);
	return WIN;
}


void reveal_all_mines(struct cell board[17][17], int sign, int size)
{
	int i, j;
	int max_row = size;
	int max_col = size;

	if (sign == LOSE)
	{
		
		for (i = 0; i < max_row; i++)
		{
			for (j = 0; j < max_col; j++)
			{
				if (board[i][j].mine == 1)
				{
					board[i][j].opened = 1;
					board[i][j].flagged = 0;
				}
			}
		}
		print_board(size, board);
		
	}
	
}